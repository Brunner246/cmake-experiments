# ==============================================================================
# Header-Only Library: mathutils
# ==============================================================================
# Demonstrates an INTERFACE library - a library with no compiled code,
# only headers that provide inline/template functions.
#
# Key differences from regular (compiled) libraries:
#   - add_library(... INTERFACE) instead of add_library(...)
#   - All target commands use INTERFACE keyword (not PUBLIC/PRIVATE)
#   - No source files to compile (.cpp files)
#   - Zero runtime overhead - everything is inlined at compile time
#   - Cannot have VERSION/SOVERSION properties (no binary to version)
# ==============================================================================

message(STATUS "=== Directory Information (mathutils) ===")
message(STATUS "CMAKE_CURRENT_SOURCE_DIR: ${CMAKE_CURRENT_SOURCE_DIR}")
message(STATUS "CMAKE_CURRENT_BINARY_DIR: ${CMAKE_CURRENT_BINARY_DIR}")

# Create an INTERFACE library (header-only)
# INTERFACE means:
#   - No compilation needed
#   - All properties are for consumers only
#   - Used with header-only libraries, imported targets, or usage requirements
add_library(mathutils INTERFACE)

# Add an alias for consistency with other libraries
add_library(mathutils::mathutils ALIAS mathutils)

# ==============================================================================
# Header Files
# ==============================================================================
# For INTERFACE libraries, use FILE_SET to manage headers (CMake 3.23+)
# This ensures headers are properly tracked and installed
# ==============================================================================
target_sources(mathutils
    INTERFACE
        FILE_SET HEADERS
        BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/..
        FILES mathutils.h
)

# ==============================================================================
# Include Directories
# ==============================================================================
# INTERFACE: Only propagated to consumers, not used for building mathutils itself
# (because there's nothing to build!)
# ==============================================================================
target_include_directories(mathutils
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/..>
        $<INSTALL_INTERFACE:include>
)

# ==============================================================================
# C++ Standard Requirement
# ==============================================================================
# INTERFACE: Consumers must use at least C++20
# This ensures that C++20 features (like constexpr, concepts) work correctly
# ==============================================================================
#target_compile_features(mathutils
#    INTERFACE
#        cxx_std_20
#)

# ==============================================================================
# Installation Rules
# ==============================================================================
# Even header-only libraries should be installable for use by other projects
# ==============================================================================
install(TARGETS mathutils
    EXPORT mathutilsTargets
    FILE_SET HEADERS DESTINATION include
)

# Export targets for find_package()
install(EXPORT mathutilsTargets
    FILE mathutilsTargets.cmake
    NAMESPACE mathutils::
    DESTINATION lib/cmake/mathutils
)

# ==============================================================================
# Educational Notes
# ==============================================================================
# Why use INTERFACE libraries?
#   1. Header-only code (templates, constexpr, inline functions)
#   2. No linking required - just #include the header
#   3. Zero runtime overhead - everything is compile-time
#   4. Easy to distribute - just copy headers
#   5. Modern CMake best practice for header-only code
#
# Common use cases:
#   - Template libraries (like C++ STL)
#   - Header-only utility libraries (like this one)
#   - Compile-time configuration/options
#   - Wrapper libraries that just provide usage requirements
# ==============================================================================
