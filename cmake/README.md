# Custom CMake Modules

This directory contains custom CMake functions and utilities used throughout the project.

## Available Modules

### CompilerWarnings.cmake

Provides functions for setting comprehensive compiler warnings on targets.

**Functions:**
- `set_target_warnings(target_name [WERROR])` - Applies platform-specific compiler warnings

**Example:**
```cmake
set_target_warnings(mylib WERROR)
```

### ProjectVersion.cmake

Utilities for version management and project information display.

**Functions:**
- `generate_version_header(TARGET target NAMESPACE ns [OUTPUT_FILE path])` - Generates a C++ version header
- `print_project_info()` - Prints comprehensive project information to console

**Example:**
```cmake
generate_version_header(
    TARGET mylib
    NAMESPACE mylib
    OUTPUT_FILE ${CMAKE_CURRENT_BINARY_DIR}/include/mylib/version.h
)
```

### TargetHelpers.cmake

Helper functions for target creation and configuration.

**Functions:**
- `add_library_with_alias(NAME name NAMESPACE ns [SHARED|STATIC|INTERFACE] [SOURCES ...])` - Creates library with namespaced alias
- `target_set_output_directories(TARGET name [RUNTIME_DIR path] [LIBRARY_DIR path] [ARCHIVE_DIR path])` - Sets output directories
- `target_enable_sanitizers(TARGET name [ADDRESS] [UNDEFINED] [THREAD] [MEMORY])` - Enables sanitizers (GCC/Clang only)
- `target_copy_dll_post_build(TARGET name DLLS ...)` - Copies DLLs post-build (Windows only)

**Example:**
```cmake
add_library_with_alias(
    NAME mylib
    NAMESPACE myproject
    SHARED
    SOURCES src/file1.cpp src/file2.cpp
)

target_enable_sanitizers(TARGET mylib ADDRESS UNDEFINED)
```

### InstallHelpers.cmake

Functions for simplified installation configuration.

**Functions:**
- `install_target_with_export(TARGET name EXPORT export_name [NAMESPACE ns] ...)` - Installs target with export config
- `generate_config_files(PACKAGE name [VERSION ver] [COMPATIBILITY mode])` - Generates CMake package config files
- `install_runtime_dependencies(TARGETS ... [DESTINATION path])` - Installs runtime dependencies (CMake 3.21+)

**Example:**
```cmake
install_target_with_export(
    TARGET mylib
    EXPORT mylibTargets
    NAMESPACE myproject
)

generate_config_files(
    PACKAGE mylib
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)
```

### VcpkgHelpers.cmake

Utilities for vcpkg package manager integration.

**Functions:**
- `vcpkg_install_package(PACKAGE name [COMPONENTS ...] [REQUIRED])` - Find and verify vcpkg packages
- `print_vcpkg_info()` - Display vcpkg configuration information
- `target_link_vcpkg_package(TARGET name PACKAGE pkg [COMPONENTS ...] [LINK_LIBRARIES ...])` - Simplified vcpkg package linking

**Example:**
```cmake
include(VcpkgHelpers)

print_vcpkg_info()

vcpkg_install_package(PACKAGE fmt REQUIRED)
target_link_vcpkg_package(
    TARGET myapp
    PACKAGE fmt
    LINK_LIBRARIES fmt::fmt
)
```

## Usage

These modules are automatically included in the main `CMakeLists.txt`:

```cmake
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(CompilerWarnings)
include(ProjectVersion)
include(TargetHelpers)
include(InstallHelpers)
include(VcpkgHelpers)
```

## Best Practices

1. **Function Naming**: Use descriptive names with prefixes (e.g., `target_*`, `set_*`)
2. **Argument Parsing**: Use `cmake_parse_arguments()` for flexible function arguments
3. **Error Handling**: Validate required arguments with `FATAL_ERROR` messages
4. **Documentation**: Add clear function documentation at the top of each module
5. **Platform Checks**: Guard platform-specific code with appropriate conditionals

## Adding New Modules

To add a new custom module:

1. Create `cmake/YourModule.cmake`
2. Add documentation header with function descriptions
3. Include the module in root `CMakeLists.txt`: `include(YourModule)`
4. Update this README with the new module documentation
