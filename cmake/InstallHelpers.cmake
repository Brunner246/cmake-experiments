# InstallHelpers.cmake
# Custom CMake functions for installation configuration

# ==============================================================================
# install_target_with_export
# ==============================================================================
# Installs a target with proper export configuration
#
# Usage:
#   install_target_with_export(
#       TARGET target_name
#       EXPORT export_name
#       [NAMESPACE namespace]
#       [RUNTIME_DEST bin]
#       [LIBRARY_DEST lib]
#       [ARCHIVE_DEST lib]
#       [INCLUDES_DEST include]
#   )
#
# Example:
#   install_target_with_export(
#       TARGET mylib
#       EXPORT mylibTargets
#       NAMESPACE myproject
#   )
# ==============================================================================
function(install_target_with_export)
    set(OPTIONS)
    set(ONE_VALUE_ARGS TARGET EXPORT NAMESPACE RUNTIME_DEST LIBRARY_DEST ARCHIVE_DEST INCLUDES_DEST)
    set(MULTI_VALUE_ARGS)
    cmake_parse_arguments(ARG "${OPTIONS}" "${ONE_VALUE_ARGS}" "${MULTI_VALUE_ARGS}" ${ARGN})
    
    # Validate required arguments
    if(NOT ARG_TARGET)
        message(FATAL_ERROR "install_target_with_export: TARGET argument is required")
    endif()
    
    if(NOT ARG_EXPORT)
        message(FATAL_ERROR "install_target_with_export: EXPORT argument is required")
    endif()
    
    # Set default destinations
    if(NOT ARG_RUNTIME_DEST)
        set(ARG_RUNTIME_DEST "bin")
    endif()
    
    if(NOT ARG_LIBRARY_DEST)
        set(ARG_LIBRARY_DEST "lib")
    endif()
    
    if(NOT ARG_ARCHIVE_DEST)
        set(ARG_ARCHIVE_DEST "lib")
    endif()
    
    if(NOT ARG_INCLUDES_DEST)
        set(ARG_INCLUDES_DEST "include")
    endif()
    
    # Install the target
    install(TARGETS ${ARG_TARGET}
        EXPORT ${ARG_EXPORT}
        RUNTIME DESTINATION ${ARG_RUNTIME_DEST}
            COMPONENT ${ARG_TARGET}_Runtime
        LIBRARY DESTINATION ${ARG_LIBRARY_DEST}
            COMPONENT ${ARG_TARGET}_Runtime
            NAMELINK_COMPONENT ${ARG_TARGET}_Development
        ARCHIVE DESTINATION ${ARG_ARCHIVE_DEST}
            COMPONENT ${ARG_TARGET}_Development
        INCLUDES DESTINATION ${ARG_INCLUDES_DEST}
    )
    
    # Install the export
    if(ARG_NAMESPACE)
        set(NAMESPACE_ARG NAMESPACE ${ARG_NAMESPACE})
    else()
        set(NAMESPACE_ARG)
    endif()
    
    install(EXPORT ${ARG_EXPORT}
        FILE ${ARG_EXPORT}.cmake
        ${NAMESPACE_ARG}
        DESTINATION lib/cmake/${ARG_TARGET}
        COMPONENT ${ARG_TARGET}_Development
    )
    
    message(STATUS "Configured installation for target: ${ARG_TARGET}")
endfunction()

# ==============================================================================
# generate_config_files
# ==============================================================================
# Generates CMake package configuration files
#
# Usage:
#   generate_config_files(
#       PACKAGE package_name
#       [VERSION version]
#       [COMPATIBILITY SameMajorVersion|SameMinorVersion|ExactVersion|AnyNewerVersion]
#       [INSTALL_DEST path]
#   )
#
# Example:
#   generate_config_files(
#       PACKAGE mylib
#       VERSION ${PROJECT_VERSION}
#       COMPATIBILITY SameMajorVersion
#   )
# ==============================================================================
function(generate_config_files)
    set(OPTIONS)
    set(ONE_VALUE_ARGS PACKAGE VERSION COMPATIBILITY INSTALL_DEST)
    set(MULTI_VALUE_ARGS)
    cmake_parse_arguments(ARG "${OPTIONS}" "${ONE_VALUE_ARGS}" "${MULTI_VALUE_ARGS}" ${ARGN})
    
    if(NOT ARG_PACKAGE)
        message(FATAL_ERROR "generate_config_files: PACKAGE argument is required")
    endif()
    
    # Set defaults
    if(NOT ARG_VERSION)
        set(ARG_VERSION ${PROJECT_VERSION})
    endif()
    
    if(NOT ARG_COMPATIBILITY)
        set(ARG_COMPATIBILITY SameMajorVersion)
    endif()
    
    if(NOT ARG_INSTALL_DEST)
        set(ARG_INSTALL_DEST "lib/cmake/${ARG_PACKAGE}")
    endif()
    
    # Include necessary modules
    include(CMakePackageConfigHelpers)
    
    # Generate the config file
    configure_package_config_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/cmake/${ARG_PACKAGE}Config.cmake.in"
        "${CMAKE_CURRENT_BINARY_DIR}/${ARG_PACKAGE}Config.cmake"
        INSTALL_DESTINATION ${ARG_INSTALL_DEST}
    )
    
    # Generate the version file
    write_basic_package_version_file(
        "${CMAKE_CURRENT_BINARY_DIR}/${ARG_PACKAGE}ConfigVersion.cmake"
        VERSION ${ARG_VERSION}
        COMPATIBILITY ${ARG_COMPATIBILITY}
    )
    
    # Install the config files
    install(FILES
        "${CMAKE_CURRENT_BINARY_DIR}/${ARG_PACKAGE}Config.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/${ARG_PACKAGE}ConfigVersion.cmake"
        DESTINATION ${ARG_INSTALL_DEST}
    )
    
    message(STATUS "Generated CMake config files for: ${ARG_PACKAGE}")
endfunction()

# ==============================================================================
# install_runtime_dependencies
# ==============================================================================
# Installs runtime dependencies (DLLs) alongside executables (CMake 3.21+)
#
# Usage:
#   install_runtime_dependencies(
#       TARGETS target1 target2 ...
#       [DESTINATION path]
#   )
# ==============================================================================
function(install_runtime_dependencies)
    set(OPTIONS)
    set(ONE_VALUE_ARGS DESTINATION)
    set(MULTI_VALUE_ARGS TARGETS)
    cmake_parse_arguments(ARG "${OPTIONS}" "${ONE_VALUE_ARGS}" "${MULTI_VALUE_ARGS}" ${ARGN})
    
    if(NOT ARG_TARGETS)
        message(FATAL_ERROR "install_runtime_dependencies: TARGETS argument is required")
    endif()
    
    if(NOT ARG_DESTINATION)
        set(ARG_DESTINATION "bin")
    endif()
    
    # Require CMake 3.21+ for this feature
    if(CMAKE_VERSION VERSION_LESS 3.21)
        message(WARNING "install_runtime_dependencies requires CMake 3.21+")
        return()
    endif()
    
    install(RUNTIME_DEPENDENCY_SET ${ARG_TARGETS}
        PRE_EXCLUDE_REGEXES
            "api-ms-.*"  # Windows API sets
            "ext-ms-.*"  # Windows extensions
        POST_EXCLUDE_REGEXES
            ".*system32/.*\\.dll"  # Windows system DLLs
        DESTINATION ${ARG_DESTINATION}
    )
    
    message(STATUS "Configured runtime dependency installation for: ${ARG_TARGETS}")
endfunction()
