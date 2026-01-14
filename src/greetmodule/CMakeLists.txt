# C++20 Module Library - greetmodule
# Demonstrates modern CMake with C++20 modules support

# ==============================================================================
# C++20 Modules Library
# ==============================================================================
# IMPORTANT: C++20 modules are different from traditional header-based libraries
# 
# Key differences:
# 1. Use FILE_SET CXX_MODULES instead of FILE_SET HEADERS
# 2. Module files (.cppm, .ixx) are both interface AND implementation
# 3. No separate header files needed for module interface units
# 4. CMake automatically handles module dependency scanning
# 5. Better build times due to improved dependency tracking
# 6. No include guards needed - modules are imported once
#
# Module file extensions:
# - .cppm : C++ Module (cross-platform standard)
# - .ixx  : MSVC convention
# - .mpp  : Alternative convention
#
# Module Types Demonstrated:
# 1. Header-only module (greetings.ixx) - all inline functions
# 2. Module with implementation (math.ixx + math.cpp) - interface + compiled code
# 3. Partitioned module (utils.ixx + utils-*.ixx) - primary interface with partitions
# ==============================================================================

# Create the module library
# Use STATIC or SHARED depending on your needs
# Note: Modules work with both static and shared libraries
add_library(greetmodule)

# Add alias for consistent namespace usage
add_library(greetmodule::greetmodule ALIAS greetmodule)

# Add module source files using FILE_SET CXX_MODULES
# This tells CMake that these files contain C++20 module interface units
# CMake will automatically scan for module dependencies
target_sources(greetmodule
    PUBLIC
        FILE_SET CXX_MODULES
        BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}
        FILES
            greetings.ixx           # Header-only module (all inline)
            math.ixx                # Module with separate implementation
            utils.ixx               # Primary module interface (with partitions)
            utils-string.ixx        # Module partition: string utilities
            utils-numeric.ixx       # Module partition: numeric utilities
    PRIVATE
        math.cpp                    # Implementation for math module
)

# Module libraries require C++20 minimum
# This is enforced for any target that links to this library
# target_compile_features(greetmodule PUBLIC cxx_std_20)

# Generate export header for cross-platform symbol visibility
include(GenerateExportHeader)
generate_export_header(greetmodule
    BASE_NAME greetmodule
    EXPORT_FILE_NAME greetmodule_export.h
    EXPORT_MACRO_NAME GREETMODULE_API
)

# Add the binary directory to include paths so generated export header can be found
target_include_directories(greetmodule
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
        $<INSTALL_INTERFACE:include>
)

# MSVC-specific: Enable C++20 modules explicitly
#if(MSVC)
#    target_compile_options(greetmodule
#        PUBLIC
#            /experimental:module  # Enable module support
#            /std:c++20           # C++20 standard
#    )
#endif()

# ==============================================================================
# Installation Rules for Module Libraries
# ==============================================================================
# Installing modules is similar to regular libraries, but:
# 1. Module interface files (.cppm) are installed instead of headers
# 2. Pre-compiled module files (.ifc, .pcm) may also be installed
# 3. The build system must support module import

install(TARGETS greetmodule
    EXPORT greetmoduleTargets
    
    # Library binaries (if not header-only)
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    RUNTIME DESTINATION bin
    
    # Module interface files
    FILE_SET CXX_MODULES
        DESTINATION include/greetmodule
    
    # Include module interface in installation
    INCLUDES DESTINATION include
)

# Install export configuration for find_package() support
install(EXPORT greetmoduleTargets
    FILE greetmoduleTargets.cmake
    NAMESPACE greetmodule::
    DESTINATION lib/cmake/greetmodule
)

# ==============================================================================
# Module vs Header-Only vs Regular Library Comparison
# ==============================================================================
#
# Feature                  | Module Library    | Header-Only       | Regular Library
# -------------------------|-------------------|-------------------|------------------
# CMake target type        | add_library()     | INTERFACE         | add_library()
# Source organization      | FILE_SET          | FILE_SET          | target_sources()
#                          | CXX_MODULES       | HEADERS           | PRIVATE .cpp
# File extensions          | .cppm, .ixx       | .h, .hpp          | .cpp, .h
# Compilation              | Compiled once     | Compiled in       | Compiled once
#                          | per module        | each TU           | per source
# Include/Import           | import module     | #include          | #include + link
# Build time               | Fast (cached)     | Slow (recompile)  | Medium
# Encapsulation            | Strong            | Weak              | Medium
# Binary compatibility     | Better            | N/A               | ABI concerns
# C++ Standard required    | C++20+            | Any               | Any
# Toolchain support        | Limited (new)     | Universal         | Universal
# IDE support              | Emerging          | Excellent         | Excellent
#
# ==============================================================================

message(STATUS "Module library 'greetmodule' configured with C++20 modules support")
