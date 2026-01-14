# Minimum CMake version required
# 4.2.1 required for:
#   - Full C++20 modules support with FILE_SET CXX_MODULES
#   - Improved module dependency scanning
#   - Enhanced import std support
# 3.28+ introduced experimental C++20 module support
cmake_minimum_required(VERSION 4.1.2)

# Project declaration with version and languages
project(cmaker VERSION 0.1.0 LANGUAGES C CXX)

# ==============================================================================
# Custom CMake Modules
# ==============================================================================
# Add cmake directory to module path for custom functions
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

# Include custom CMake modules
include(CompilerWarnings)
include(ProjectVersion)
include(TargetHelpers)
include(InstallHelpers)
include(VcpkgHelpers)

# ==============================================================================
# Project Configuration
# ==============================================================================

# Set C++ standard
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Export compile commands for IDEs (clangd, etc.)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Organize targets into folders in IDEs
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

# ==============================================================================
# Build Options
# ==============================================================================

# Option to build shared or static libraries
option(BUILD_SHARED_LIBS "Build shared libraries" ON)

# Option to build tests
option(BUILD_TESTS "Build test executables" ON)

# Option for verbose output
option(VERBOSE_OUTPUT "Enable verbose CMake output" OFF)

# ==============================================================================
# Compiler Configuration
# ==============================================================================

# Set default build type if not specified
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    message(STATUS "Setting build type to 'Release' as none was specified.")
    set(CMAKE_BUILD_TYPE "Release" CACHE STRING "Choose the type of build." FORCE)
    # Set possible values for cmake-gui
    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS
        "Debug" "Release" "MinSizeRel" "RelWithDebInfo")
endif()

# ==============================================================================
# Platform-Specific Settings
# ==============================================================================
if(WIN32)
    # Windows: Enable multi-processor compilation (MSVC)
    add_compile_options($<$<CXX_COMPILER_ID:MSVC>:/MP>)
    
    # Set runtime library using modern CMake 3.15+ property
    # DLL = dynamic runtime, static would be without DLL
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
    
    # Enable Windows 10+ features if needed
    # add_compile_definitions(_WIN32_WINNT=0x0A00)
endif()

if(UNIX AND NOT APPLE)
    # Linux-specific settings
    # Enable PIC for shared libraries (usually default)
    set(CMAKE_POSITION_INDEPENDENT_CODE ON)
endif()

if(APPLE)
    # macOS-specific settings
    # Set minimum macOS version if needed
    # set(CMAKE_OSX_DEPLOYMENT_TARGET "10.15" CACHE STRING "Minimum macOS version")
endif()

# ==============================================================================
# Output Directories
# ==============================================================================

# Set output directories for binaries and libraries
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# Per-configuration output directories for multi-config generators
foreach(CONFIG ${CMAKE_CONFIGURATION_TYPES})
    string(TOUPPER ${CONFIG} CONFIG_UPPER)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${CONFIG_UPPER} ${CMAKE_BINARY_DIR}/bin/${CONFIG})
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY_${CONFIG_UPPER} ${CMAKE_BINARY_DIR}/lib/${CONFIG})
    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY_${CONFIG_UPPER} ${CMAKE_BINARY_DIR}/lib/${CONFIG})
endforeach()

# ==============================================================================
# Information Messages
# ==============================================================================

message(STATUS "=== Build Configuration ===")
message(STATUS "CMake version: ${CMAKE_VERSION}")
message(STATUS "Project: ${PROJECT_NAME} v${PROJECT_VERSION}")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ Compiler: ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Build shared libs: ${BUILD_SHARED_LIBS}")
message(STATUS "Build tests: ${BUILD_TESTS}")

message(STATUS "=== Directory Information (Root) ===")
message(STATUS "CMAKE_SOURCE_DIR: ${CMAKE_SOURCE_DIR}")
message(STATUS "CMAKE_BINARY_DIR: ${CMAKE_BINARY_DIR}")
message(STATUS "CMAKE_CURRENT_SOURCE_DIR: ${CMAKE_CURRENT_SOURCE_DIR}")
message(STATUS "CMAKE_CURRENT_BINARY_DIR: ${CMAKE_CURRENT_BINARY_DIR}")
message(STATUS "CMAKE_CURRENT_LIST_DIR: ${CMAKE_CURRENT_LIST_DIR}")
message(STATUS "CMAKE_CURRENT_LIST_FILE: ${CMAKE_CURRENT_LIST_FILE}")
message(STATUS "CMAKE_CURRENT_LIST_LINE: ${CMAKE_CURRENT_LIST_LINE}")

if(VERBOSE_OUTPUT)
    message(STATUS "Source directory: ${CMAKE_SOURCE_DIR}")
    message(STATUS "Binary directory: ${CMAKE_BINARY_DIR}")
    message(STATUS "ENV Flags: $ENV{CXXFLAGS}")
    message(STATUS "Standard Flags: ${CMAKE_CXX_FLAGS}")
    message(STATUS "Debug Flags: ${CMAKE_CXX_FLAGS_DEBUG}")
    message(STATUS "Release Flags: ${CMAKE_CXX_FLAGS_RELEASE}")
    message(STATUS "MinSizeRel Flags: ${CMAKE_CXX_FLAGS_MINSIZEREL}")
    message(STATUS "RelWithDebInfo Flags: ${CMAKE_CXX_FLAGS_RELWITHDEBINFO}")
endif()

# ==============================================================================
# Subdirectories
# ==============================================================================

# Add source directory
add_subdirectory(src)

# Add tests if enabled
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# ==============================================================================
# Installation Rules (Examples)
# ==============================================================================

# Install targets will be defined in subdirectory CMakeLists

# ==============================================================================
# CPack Configuration (Optional Package Generation)
# ==============================================================================

include(CPack)

# ==============================================================================
# Custom Targets
# ==============================================================================

# Add a custom target to print configuration
add_custom_target(print-config
    COMMAND ${CMAKE_COMMAND} -E echo "Configuration: ${CMAKE_BUILD_TYPE}"
    COMMAND ${CMAKE_COMMAND} -E echo "Compiler: ${CMAKE_CXX_COMPILER}"
    COMMAND ${CMAKE_COMMAND} -E echo "Install prefix: ${CMAKE_INSTALL_PREFIX}"
    COMMENT "Printing build configuration"
    VERBATIM
)

