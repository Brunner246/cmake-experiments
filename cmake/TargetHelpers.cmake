# TargetHelpers.cmake
# Custom CMake helper functions for target configuration

# ==============================================================================
# add_library_with_alias
# ==============================================================================
# Creates a library and automatically adds a namespaced alias
#
# Usage:
#   add_library_with_alias(
#       NAME target_name
#       NAMESPACE namespace
#       [SHARED|STATIC|INTERFACE]
#       [SOURCES source1.cpp source2.cpp ...]
#   )
#
# Example:
#   add_library_with_alias(
#       NAME mylib
#       NAMESPACE myproject
#       SHARED
#       SOURCES src/file1.cpp src/file2.cpp
#   )
#   # Creates library "mylib" with alias "myproject::mylib"
# ==============================================================================
function(add_library_with_alias)
    set(OPTIONS SHARED STATIC INTERFACE)
    set(ONE_VALUE_ARGS NAME NAMESPACE)
    set(MULTI_VALUE_ARGS SOURCES)
    cmake_parse_arguments(ARG "${OPTIONS}" "${ONE_VALUE_ARGS}" "${MULTI_VALUE_ARGS}" ${ARGN})
    
    # Validate required arguments
    if(NOT ARG_NAME)
        message(FATAL_ERROR "add_library_with_alias: NAME argument is required")
    endif()
    
    if(NOT ARG_NAMESPACE)
        message(FATAL_ERROR "add_library_with_alias: NAMESPACE argument is required")
    endif()
    
    # Determine library type
    if(ARG_SHARED)
        set(LIB_TYPE SHARED)
    elseif(ARG_STATIC)
        set(LIB_TYPE STATIC)
    elseif(ARG_INTERFACE)
        set(LIB_TYPE INTERFACE)
    else()
        set(LIB_TYPE "") # Use default from BUILD_SHARED_LIBS
    endif()
    
    # Create the library
    if(ARG_SOURCES)
        add_library(${ARG_NAME} ${LIB_TYPE} ${ARG_SOURCES})
    else()
        add_library(${ARG_NAME} ${LIB_TYPE})
    endif()
    
    # Add the namespaced alias
    add_library(${ARG_NAMESPACE}::${ARG_NAME} ALIAS ${ARG_NAME})
    
    message(STATUS "Created library: ${ARG_NAME} with alias ${ARG_NAMESPACE}::${ARG_NAME}")
endfunction()

# ==============================================================================
# target_set_output_directories
# ==============================================================================
# Sets consistent output directories for a target
#
# Usage:
#   target_set_output_directories(
#       TARGET target_name
#       [RUNTIME_DIR path]
#       [LIBRARY_DIR path]
#       [ARCHIVE_DIR path]
#   )
# ==============================================================================
function(target_set_output_directories)
    set(OPTIONS)
    set(ONE_VALUE_ARGS TARGET RUNTIME_DIR LIBRARY_DIR ARCHIVE_DIR)
    set(MULTI_VALUE_ARGS)
    cmake_parse_arguments(ARG "${OPTIONS}" "${ONE_VALUE_ARGS}" "${MULTI_VALUE_ARGS}" ${ARGN})
    
    if(NOT ARG_TARGET)
        message(FATAL_ERROR "target_set_output_directories: TARGET argument is required")
    endif()
    
    # Set default directories if not provided
    if(NOT ARG_RUNTIME_DIR)
        set(ARG_RUNTIME_DIR "${CMAKE_BINARY_DIR}/bin")
    endif()
    
    if(NOT ARG_LIBRARY_DIR)
        set(ARG_LIBRARY_DIR "${CMAKE_BINARY_DIR}/lib")
    endif()
    
    if(NOT ARG_ARCHIVE_DIR)
        set(ARG_ARCHIVE_DIR "${CMAKE_BINARY_DIR}/lib")
    endif()
    
    # Set the properties
    set_target_properties(${ARG_TARGET} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${ARG_RUNTIME_DIR}"
        LIBRARY_OUTPUT_DIRECTORY "${ARG_LIBRARY_DIR}"
        ARCHIVE_OUTPUT_DIRECTORY "${ARG_ARCHIVE_DIR}"
    )
    
    # For multi-configuration generators (Visual Studio, Xcode)
    foreach(CONFIG ${CMAKE_CONFIGURATION_TYPES})
        string(TOUPPER ${CONFIG} CONFIG_UPPER)
        set_target_properties(${ARG_TARGET} PROPERTIES
            RUNTIME_OUTPUT_DIRECTORY_${CONFIG_UPPER} "${ARG_RUNTIME_DIR}/${CONFIG}"
            LIBRARY_OUTPUT_DIRECTORY_${CONFIG_UPPER} "${ARG_LIBRARY_DIR}/${CONFIG}"
            ARCHIVE_OUTPUT_DIRECTORY_${CONFIG_UPPER} "${ARG_ARCHIVE_DIR}/${CONFIG}"
        )
    endforeach()
endfunction()

# ==============================================================================
# target_enable_sanitizers
# ==============================================================================
# Enables address and undefined behavior sanitizers for a target
#
# Usage:
#   target_enable_sanitizers(
#       TARGET target_name
#       [ADDRESS]
#       [UNDEFINED]
#       [THREAD]
#       [MEMORY]
#   )
#
# Example:
#   target_enable_sanitizers(TARGET mylib ADDRESS UNDEFINED)
# ==============================================================================
function(target_enable_sanitizers)
    set(OPTIONS ADDRESS UNDEFINED THREAD MEMORY)
    set(ONE_VALUE_ARGS TARGET)
    set(MULTI_VALUE_ARGS)
    cmake_parse_arguments(ARG "${OPTIONS}" "${ONE_VALUE_ARGS}" "${MULTI_VALUE_ARGS}" ${ARGN})
    
    if(NOT ARG_TARGET)
        message(FATAL_ERROR "target_enable_sanitizers: TARGET argument is required")
    endif()
    
    # Only supported on GCC/Clang
    if(NOT CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        message(WARNING "Sanitizers are only supported on GCC and Clang")
        return()
    endif()
    
    set(SANITIZERS "")
    
    if(ARG_ADDRESS)
        list(APPEND SANITIZERS "address")
    endif()
    
    if(ARG_UNDEFINED)
        list(APPEND SANITIZERS "undefined")
    endif()
    
    if(ARG_THREAD)
        list(APPEND SANITIZERS "thread")
    endif()
    
    if(ARG_MEMORY)
        list(APPEND SANITIZERS "memory")
    endif()
    
    if(SANITIZERS)
        list(JOIN SANITIZERS "," SANITIZERS_STR)
        
        target_compile_options(${ARG_TARGET} PRIVATE
            -fsanitize=${SANITIZERS_STR}
            -fno-omit-frame-pointer
        )
        
        target_link_options(${ARG_TARGET} PRIVATE
            -fsanitize=${SANITIZERS_STR}
        )
        
        message(STATUS "Enabled sanitizers for ${ARG_TARGET}: ${SANITIZERS_STR}")
    endif()
endfunction()

# ==============================================================================
# target_copy_dll_post_build
# ==============================================================================
# Copies DLL dependencies to the executable directory after build (Windows only)
#
# Usage:
#   target_copy_dll_post_build(TARGET target_name DLLS dll1 dll2 ...)
#
# Example:
#   target_copy_dll_post_build(
#       TARGET myapp
#       DLLS $<TARGET_FILE:mylib> $<TARGET_FILE:otherlib>
#   )
# ==============================================================================
function(target_copy_dll_post_build)
    set(OPTIONS)
    set(ONE_VALUE_ARGS TARGET)
    set(MULTI_VALUE_ARGS DLLS)
    cmake_parse_arguments(ARG "${OPTIONS}" "${ONE_VALUE_ARGS}" "${MULTI_VALUE_ARGS}" ${ARGN})
    
    if(NOT ARG_TARGET)
        message(FATAL_ERROR "target_copy_dll_post_build: TARGET argument is required")
    endif()
    
    if(NOT ARG_DLLS)
        message(FATAL_ERROR "target_copy_dll_post_build: DLLS argument is required")
    endif()
    
    if(WIN32)
        foreach(DLL ${ARG_DLLS})
            add_custom_command(TARGET ${ARG_TARGET} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    ${DLL}
                    $<TARGET_FILE_DIR:${ARG_TARGET}>
                COMMENT "Copying DLL to output directory: ${DLL}"
            )
        endforeach()
    endif()
endfunction()
