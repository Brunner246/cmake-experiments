# VcpkgHelpers.cmake
# Custom CMake functions for vcpkg integration

# ==============================================================================
# vcpkg_install_package
# ==============================================================================
# Ensures a vcpkg package is available and finds it
#
# Usage:
#   vcpkg_install_package(
#       PACKAGE package_name
#       [COMPONENTS comp1 comp2 ...]
#       [REQUIRED]
#   )
#
# Example:
#   vcpkg_install_package(PACKAGE fmt REQUIRED)
#   vcpkg_install_package(PACKAGE boost COMPONENTS filesystem system)
# ==============================================================================
function(vcpkg_install_package)
    set(OPTIONS REQUIRED)
    set(ONE_VALUE_ARGS PACKAGE)
    set(MULTI_VALUE_ARGS COMPONENTS)
    cmake_parse_arguments(ARG "${OPTIONS}" "${ONE_VALUE_ARGS}" "${MULTI_VALUE_ARGS}" ${ARGN})
    
    if(NOT ARG_PACKAGE)
        message(FATAL_ERROR "vcpkg_install_package: PACKAGE argument is required")
    endif()
    
    # Construct find_package arguments
    set(FIND_ARGS ${ARG_PACKAGE})
    
    if(ARG_COMPONENTS)
        list(APPEND FIND_ARGS COMPONENTS ${ARG_COMPONENTS})
    endif()
    
    if(ARG_REQUIRED)
        list(APPEND FIND_ARGS REQUIRED)
    endif()
    
    # Try to find the package
    find_package(${FIND_ARGS})
    
    if(${ARG_PACKAGE}_FOUND OR ${ARG_PACKAGE}_FOUND)
        message(STATUS "Found vcpkg package: ${ARG_PACKAGE}")
    elseif(ARG_REQUIRED)
        message(FATAL_ERROR "Required vcpkg package not found: ${ARG_PACKAGE}")
    else()
        message(WARNING "Optional vcpkg package not found: ${ARG_PACKAGE}")
    endif()
endfunction()

# ==============================================================================
# print_vcpkg_info
# ==============================================================================
# Prints vcpkg configuration information
#
# Usage:
#   print_vcpkg_info()
# ==============================================================================
function(print_vcpkg_info)
    message(STATUS "")
    message(STATUS "========================================")
    message(STATUS "vcpkg Configuration")
    message(STATUS "========================================")
    
    if(DEFINED ENV{VCPKG_ROOT})
        message(STATUS "VCPKG_ROOT:           $ENV{VCPKG_ROOT}")
    else()
        message(STATUS "VCPKG_ROOT:           Not set")
    endif()
    
    if(DEFINED VCPKG_TARGET_TRIPLET)
        message(STATUS "Target Triplet:       ${VCPKG_TARGET_TRIPLET}")
    elseif(DEFINED ENV{VCPKG_DEFAULT_TRIPLET})
        message(STATUS "Target Triplet:       $ENV{VCPKG_DEFAULT_TRIPLET} (from environment)")
    else()
        message(STATUS "Target Triplet:       Default (x64-windows)")
    endif()
    
    if(DEFINED VCPKG_OVERLAY_TRIPLETS)
        message(STATUS "Overlay Triplets:     ${VCPKG_OVERLAY_TRIPLETS}")
    endif()
    
    if(DEFINED VCPKG_MANIFEST_MODE)
        message(STATUS "Manifest Mode:        ${VCPKG_MANIFEST_MODE}")
    else()
        message(STATUS "Manifest Mode:        Enabled (vcpkg.json present)")
    endif()
    
    if(DEFINED VCPKG_INSTALLED_DIR)
        message(STATUS "Install Directory:    ${VCPKG_INSTALLED_DIR}")
    endif()
    
    message(STATUS "========================================")
    message(STATUS "")
endfunction()

# ==============================================================================
# target_link_vcpkg_package
# ==============================================================================
# Links a target against a vcpkg package with automatic find_package
#
# Usage:
#   target_link_vcpkg_package(
#       TARGET target_name
#       PACKAGE package_name
#       [COMPONENTS comp1 comp2 ...]
#       [LINK_LIBRARIES lib1 lib2 ...]
#   )
#
# Example:
#   target_link_vcpkg_package(
#       TARGET myapp
#       PACKAGE fmt
#       LINK_LIBRARIES fmt::fmt
#   )
# ==============================================================================
function(target_link_vcpkg_package)
    set(OPTIONS)
    set(ONE_VALUE_ARGS TARGET PACKAGE)
    set(MULTI_VALUE_ARGS COMPONENTS LINK_LIBRARIES)
    cmake_parse_arguments(ARG "${OPTIONS}" "${ONE_VALUE_ARGS}" "${MULTI_VALUE_ARGS}" ${ARGN})
    
    if(NOT ARG_TARGET)
        message(FATAL_ERROR "target_link_vcpkg_package: TARGET argument is required")
    endif()
    
    if(NOT ARG_PACKAGE)
        message(FATAL_ERROR "target_link_vcpkg_package: PACKAGE argument is required")
    endif()
    
    # Find the package
    if(ARG_COMPONENTS)
        find_package(${ARG_PACKAGE} REQUIRED COMPONENTS ${ARG_COMPONENTS})
    else()
        find_package(${ARG_PACKAGE} REQUIRED)
    endif()
    
    # Link the libraries
    if(ARG_LINK_LIBRARIES)
        target_link_libraries(${ARG_TARGET} PRIVATE ${ARG_LINK_LIBRARIES})
        message(STATUS "Linked ${ARG_TARGET} with vcpkg package: ${ARG_PACKAGE}")
    else()
        # Try to infer the library name
        if(TARGET ${ARG_PACKAGE}::${ARG_PACKAGE})
            target_link_libraries(${ARG_TARGET} PRIVATE ${ARG_PACKAGE}::${ARG_PACKAGE})
            message(STATUS "Linked ${ARG_TARGET} with vcpkg package: ${ARG_PACKAGE}::${ARG_PACKAGE}")
        else()
            message(WARNING "Could not automatically link ${ARG_PACKAGE}. Specify LINK_LIBRARIES.")
        endif()
    endif()
endfunction()
