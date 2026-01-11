# CMake Experiments

A CMake project demonstrating modern CMake practices with a shared library, executable, and tests.

## Project Structure

```
cmake-experiments/
├── src/
│   ├── mylib/          # Shared library
│   │   ├── mylib.h
│   │   ├── mylib.cpp
│   │   └── CMakeLists.txt
│   ├── mathutils/      # Header-only library
│   │   ├── mathutils.h
│   │   └── CMakeLists.txt
│   ├── greetmodule/    # C++20 Module library
│   │   ├── greetings.cppm
│   │   └── CMakeLists.txt
│   ├── main.cpp        # Main executable
│   └── CMakeLists.txt
├── tests/
│   ├── test_main.cpp   # Unit tests
│   └── CMakeLists.txt
├── CMakeLists.txt
├── CMakePresets.json
└── README.md
```

## Prerequisites

- **CMake** 4.2.1 or higher (required for C++20 modules support)
- **Visual Studio 2022** (with C++ development tools and C++20 module support)
- **Windows 10/11**

## Building the Project

### Option 1: Using CMake Presets (Recommended)

CMake presets provide a convenient way to configure and build with predefined settings.

#### 1. Configure the Project

```powershell
# Configure with default preset (shared libraries)
cmake --preset vs2022-amd64

# Or configure with static libraries
cmake --preset vs2022-amd64-static
```

#### 2. Build the Project

```powershell
# Build Debug configuration
cmake --build --preset vs2022-amd64-debug

# Build Release configuration
cmake --build --preset vs2022-amd64-release

# Build Release with Debug Info (for profiling)
cmake --build --preset vs2022-amd64-relwithdebinfo

# Build for minimum size
cmake --build --preset vs2022-amd64-minsizerel
```

#### 3. Run the Application

```powershell
# After building, run the executable
.\out\build\vs2022-amd64\bin\Debug\cmaker.exe

# Or for Release:
.\out\build\vs2022-amd64\bin\Release\cmaker.exe
```

#### 4. Run Tests

```powershell
# Run tests using CTest
ctest --preset vs2022-amd64-test

# Or run from build directory:
cd out\build\vs2022-amd64
ctest -C Debug --output-on-failure

# Or run the test executable directly:
.\out\build\vs2022-amd64\bin\Debug\mylib_tests.exe
```

### Option 2: Manual CMake Configuration

If you prefer not to use presets, you can configure and build manually:

#### 1. Configure

```powershell
# Create and enter build directory
mkdir build
cd build

# Configure with Visual Studio generator
cmake -G "Visual Studio 17 2022" -A x64 ..

# Optional: Specify build options
cmake -G "Visual Studio 17 2022" -A x64 -DBUILD_SHARED_LIBS=ON -DBUILD_TESTS=ON ..
```

#### 2. Build

```powershell
# Build Debug configuration
cmake --build . --config Debug

# Build Release configuration
cmake --build . --config Release

# Build with parallel jobs
cmake --build . --config Release -- /m
```

#### 3. Run

```powershell
# Run the application
.\bin\Debug\cmaker.exe

# Or for Release:
.\bin\Release\cmaker.exe
```

#### 4. Test

```powershell
# Run tests
ctest -C Debug --output-on-failure

# Or run the test executable directly
.\bin\Debug\mylib_tests.exe
```

## Build Configurations

| Configuration | Description | Optimization | Debug Info |
|--------------|-------------|--------------|------------|
| **Debug** | Development builds | None | Full |
| **Release** | Production builds | Maximum | None |
| **RelWithDebInfo** | Profiling/analysis | Optimized | Yes |
| **MinSizeRel** | Size-constrained | For size | Minimal |

## CMake Options

Configure the build with these options:

```powershell
# Build static libraries instead of shared
cmake --preset vs2022-amd64 -DBUILD_SHARED_LIBS=OFF

# Disable tests
cmake --preset vs2022-amd64 -DBUILD_TESTS=OFF

# Enable verbose output
cmake --preset vs2022-amd64 -DVERBOSE_OUTPUT=ON
```

## Available CMake Presets

### Configure Presets
- `vs2022-amd64` - Visual Studio 2022 x64 with shared libraries
- `vs2022-amd64-static` - Visual Studio 2022 x64 with static libraries

### Build Presets
- `vs2022-amd64-debug` - Debug build
- `vs2022-amd64-release` - Release build
- `vs2022-amd64-relwithdebinfo` - Release with debug info
- `vs2022-amd64-minsizerel` - Minimum size release
- `vs2022-static-release` - Static library release

### Test Presets
- `vs2022-amd64-test` - Run all tests

## Quick Start Commands

### Complete Build from Scratch

```powershell
# Clean start (remove old builds)
Remove-Item -Recurse -Force out -ErrorAction SilentlyContinue

# Configure
cmake --preset vs2022-amd64

# Build Release
cmake --build --preset vs2022-amd64-release

# Run tests
ctest --preset vs2022-amd64-test -C Release

# Run application
.\out\build\vs2022-amd64\bin\Release\cmaker.exe
```

### Development Workflow

```powershell
# Configure once
cmake --preset vs2022-amd64

# Build Debug for development
cmake --build --preset vs2022-amd64-debug

# Run tests during development
.\out\build\vs2022-amd64\bin\Debug\mylib_tests.exe

# Run application
.\out\build\vs2022-amd64\bin\Debug\cmaker_d.exe
```

## Custom CMake Targets

```powershell
# Print current configuration
cmake --build out/build/vs2022-amd64 --target print-config

# Run tests with verbose output (from build directory)
cmake --build out/build/vs2022-amd64 --target run-tests
```

## Inspecting CMake Settings

### List Available Presets

```powershell
# List all configure presets
cmake --list-presets

# List build presets
cmake --build --list-presets

# List test presets
ctest --list-presets
```

### View CMake Cache Variables

```powershell
# View all cache variables (after configuration)
cmake -N -L out/build/vs2022-amd64

# View all cache variables with help text
cmake -N -LA out/build/vs2022-amd64

# View only advanced variables
cmake -N -LAH out/build/vs2022-amd64

# View specific variable
cmake -L -N out/build/vs2022-amd64 | Select-String "CMAKE_CXX_COMPILER"
```

### Inspect Configuration Details

```powershell
# Open CMake GUI to inspect and modify settings
cmake-gui out/build/vs2022-amd64

# View CMakeCache.txt directly
Get-Content out/build/vs2022-amd64/CMakeCache.txt

# Search for specific settings in cache
Select-String "CMAKE_BUILD_TYPE" out/build/vs2022-amd64/CMakeCache.txt
Select-String "CMAKE_CXX_FLAGS" out/build/vs2022-amd64/CMakeCache.txt
```

### Check Build Settings

```powershell
# Print all configuration messages during configure
cmake --preset vs2022-amd64 --debug-output

# View detailed build information
cmake --build --preset vs2022-amd64-debug --verbose

# Trace CMake execution
cmake --preset vs2022-amd64 --trace

# Trace only specific files
cmake --preset vs2022-amd64 --trace-source=CMakeLists.txt
```

### Inspect Generated Files

```powershell
# View generated build files
Get-ChildItem out/build/vs2022-amd64/*.sln
Get-ChildItem out/build/vs2022-amd64/*.vcxproj

# View compile commands (if generated)
Get-Content out/build/vs2022-amd64/compile_commands.json
```

### Query Specific Variables

```powershell
# Get value of specific CMake variable
cmake -L -N out/build/vs2022-amd64 | Select-String "PROJECT_VERSION"
cmake -L -N out/build/vs2022-amd64 | Select-String "BUILD_SHARED_LIBS"
cmake -L -N out/build/vs2022-amd64 | Select-String "CMAKE_INSTALL_PREFIX"

# Print custom configuration (using our custom target)
cmake --build out/build/vs2022-amd64 --target print-config
```

### View Project Properties

```powershell
# After configuration, inspect the project structure
cd out/build/vs2022-amd64

# View all targets
cmake --build . --target help

# View build system information
cmake --system-information
```

### Check Compiler and Toolchain

```powershell
# View compiler version and path
cmake --preset vs2022-amd64 2>&1 | Select-String "compiler"

# Check what compiler CMake found
cmake -L -N out/build/vs2022-amd64 | Select-String "CMAKE_CXX_COMPILER"
cmake -L -N out/build/vs2022-amd64 | Select-String "CMAKE_C_COMPILER"
```

### Inspect Test Configuration

```powershell
# List all tests
cd out/build/vs2022-amd64
ctest -N

# Show test details
ctest --show-only

# View test properties
ctest --show-only=json-v1 | ConvertFrom-Json
```

## Cleaning and Resetting

### Clean Build Outputs

```powershell
# Clean build artifacts for specific configuration
cmake --build out/build/vs2022-amd64 --config Debug --target clean

# Clean all configurations
cmake --build out/build/vs2022-amd64 --config Debug --target clean
cmake --build out/build/vs2022-amd64 --config Release --target clean
```

### Reset CMake Cache

```powershell
# Delete CMake cache file (forces reconfiguration)
Remove-Item out/build/vs2022-amd64/CMakeCache.txt

# Then reconfigure
cmake --preset vs2022-amd64

# Or use --fresh flag to automatically clean cache during configure
cmake --preset vs2022-amd64 --fresh
```

### Remove Build Directory

```powershell
# Remove entire build directory for a preset
Remove-Item -Recurse -Force out/build/vs2022-amd64

# Remove all build directories
Remove-Item -Recurse -Force out/build

# Remove everything (build + install)
Remove-Item -Recurse -Force out
```

### Complete Clean and Rebuild

```powershell
# Full clean rebuild for specific preset
Remove-Item -Recurse -Force out/build/vs2022-amd64
cmake --preset vs2022-amd64
cmake --build --preset vs2022-amd64-release

# Or use --fresh to keep directory but clean cache
cmake --preset vs2022-amd64 --fresh
cmake --build --preset vs2022-amd64-release
```

### Clean Specific Targets

```powershell
# Clean and rebuild specific target
cd out/build/vs2022-amd64
cmake --build . --config Release --target clean
cmake --build . --config Release --target mylib
cmake --build . --config Release --target cmaker
```

### Remove Generated Files

```powershell
# Remove all generated files (cache, build files, CMake temp files)
Remove-Item -Recurse -Force out/build/vs2022-amd64/CMakeFiles
Remove-Item out/build/vs2022-amd64/CMakeCache.txt
Remove-Item out/build/vs2022-amd64/*.vcxproj* -ErrorAction SilentlyContinue
Remove-Item out/build/vs2022-amd64/*.sln -ErrorAction SilentlyContinue

# Then reconfigure
cmake --preset vs2022-amd64
```

### Clean Old Artifacts

```powershell
# Remove old executables and libraries
Remove-Item -Recurse -Force out/build/vs2022-amd64/bin -ErrorAction SilentlyContinue
Remove-Item -Recurse -Force out/build/vs2022-amd64/lib -ErrorAction SilentlyContinue

# Rebuild
cmake --build --preset vs2022-amd64-release
```

## Troubleshooting

### Visual Studio not found
Ensure Visual Studio 2022 with C++ tools is installed. You may need to run commands from the "Developer PowerShell for VS 2022".

### CMake version too old
```powershell
# Check your CMake version
cmake --version

# Update CMake from: https://cmake.org/download/
```

### Configuration issues
```powershell
# Start completely fresh
Remove-Item -Recurse -Force out
cmake --preset vs2022-amd64
cmake --build --preset vs2022-amd64-release
```

### Stale cache problems
```powershell
# Use --fresh flag to ignore existing cache
cmake --preset vs2022-amd64 --fresh
```

### Build errors after changes
```powershell
# Clean and rebuild
cmake --build out/build/vs2022-amd64 --config Release --target clean
cmake --build --preset vs2022-amd64-release
```

## Understanding CMake install()

### What is install()?

The `install()` command in CMake defines **how your project should be packaged for distribution**. It specifies:
- Which files to copy (executables, libraries, headers)
- Where to copy them (include/, lib/, bin/)
- How to make your library usable by other projects

**Key concept:** `install()` doesn't affect your build directory. It creates a separate **install tree** that contains only what you want to distribute.

### Why use install()?

1. **Package for distribution**: Prepare your project for use by others
2. **Separate build from deployment**: Build artifacts (`.obj`, `.pdb`) stay in build directory
3. **Enable find_package()**: Other projects can discover and use your library
4. **Cross-platform deployment**: Install layout works across platforms
5. **System integration**: Place files in standard system locations

### When do you need install()?

| Scenario | Need install()? | Why |
|----------|----------------|-----|
| Building for yourself only | ❌ No | Run directly from build directory |
| Creating a library for others | ✅ Yes | Others need headers + libs |
| Packaging your application | ✅ Yes | Distribute clean file structure |
| Installing to system paths | ✅ Yes | Make available system-wide |

### How to use install()

#### 1. Install Command Syntax

```cmake
install(TARGETS mylib
    EXPORT mylibTargets              # Create export file for find_package()
    LIBRARY DESTINATION lib          # Where to put .dll/.so
    ARCHIVE DESTINATION lib          # Where to put .lib/.a
    RUNTIME DESTINATION bin          # Where to put .exe
    INCLUDES DESTINATION include     # Add to INTERFACE_INCLUDE_DIRECTORIES
)
```

#### 2. Build vs Install Directories

```
Build Directory (out/build/vs2022-amd64/):
  ├── bin/
  │   ├── Debug/
  │   │   ├── cmaker_d.exe
  │   │   ├── mylib_d.dll
  │   │   └── *.pdb, *.ilk          ← Debug symbols stay here
  │   └── Release/
  ├── CMakeFiles/                    ← CMake internals
  └── CMakeCache.txt                 ← Build configuration

Install Directory (out/install/vs2022-amd64/):
  ├── bin/
  │   └── cmaker.exe                 ← Clean distribution
  │   └── mylib.dll
  ├── lib/
  │   └── mylib.lib                  ← Import libraries
  └── include/
      ├── mylib/
      │   ├── mylib.h                ← Public headers
      │   └── mylib_export.h
      ├── mathutils/
      │   └── mathutils.h
      └── greetmodule/
          └── greetings.cppm         ← Module interface files
```

#### 3. Running install()

```powershell
# Configure and build first
cmake --preset vs2022-amd64
cmake --build --preset vs2022-amd64-release

# Install to default location (CMAKE_INSTALL_PREFIX)
cmake --install out/build/vs2022-amd64 --config Release

# Install to custom location
cmake --install out/build/vs2022-amd64 --config Release --prefix C:/MyLibrary
```

#### 4. Verify Installation

```powershell
# Check what was installed
Get-ChildItem -Recurse out/install/vs2022-amd64

# Should see clean structure:
# - bin/cmaker.exe, bin/mylib.dll
# - lib/mylib.lib
# - include/mylib/mylib.h, include/mylib/mylib_export.h
# - include/mathutils/mathutils.h
```

### Examples in This Project

#### Example 1: Shared Library (mylib)

[src/mylib/CMakeLists.txt](src/mylib/CMakeLists.txt):
```cmake
# Install the library target
install(TARGETS mylib
    EXPORT mylibTargets              # Enables find_package(mylib)
    LIBRARY DESTINATION lib          # .dll on Windows with MinGW
    ARCHIVE DESTINATION lib          # .lib on Windows (import library)
    RUNTIME DESTINATION bin          # .dll on Windows with MSVC
    FILE_SET HEADERS                 # Install public headers
        DESTINATION include
)

# Install export file (for find_package() support)
install(EXPORT mylibTargets
    FILE mylibTargets.cmake
    NAMESPACE mylib::
    DESTINATION lib/cmake/mylib
)
```

**What gets installed:**
- `bin/mylib.dll` - Shared library (runtime)
- `lib/mylib.lib` - Import library (for linking)
- `include/mylib/mylib.h` - Public header
- `include/mylib/mylib_export.h` - Generated export header
- `lib/cmake/mylib/mylibTargets.cmake` - For find_package()

#### Example 2: Header-Only Library (mathutils)

[src/mathutils/CMakeLists.txt](src/mathutils/CMakeLists.txt):
```cmake
# INTERFACE library - headers only, no .cpp files
add_library(mathutils INTERFACE)

# Install headers using FILE_SET
install(TARGETS mathutils
    EXPORT mathutilsTargets
    FILE_SET HEADERS                 # Only headers to install
        DESTINATION include
)
```

**What gets installed:**
- `include/mathutils/mathutils.h` - Header-only library
- No `.lib` or `.dll` - it's all inline/template code

**Why INTERFACE?** Header-only libraries have no compiled code. Everything is in headers (templates, `constexpr`, `inline`). The `INTERFACE` keyword tells CMake:
- No build step needed
- Only manage include directories and dependencies
- Users #include and compile directly into their code

#### Example 3: Executable (cmaker)

[src/CMakeLists.txt](src/CMakeLists.txt):
```cmake
# Executables can be installed too
install(TARGETS cmaker
    RUNTIME DESTINATION bin          # Install .exe to bin/
)
```

**What gets installed:**
- `bin/cmaker.exe` - The executable

### Using Installed Libraries

After installing mylib, another project can use it:

```cmake
# In another project's CMakeLists.txt
find_package(mylib REQUIRED)

add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE mylib::mylib)
```

CMake finds the installed library using the export files created by `install(EXPORT ...)`.

### Common Install Destinations

| Type | Variable | Default (Windows) | Purpose |
|------|----------|-------------------|---------|
| Prefix | `CMAKE_INSTALL_PREFIX` | `C:/Program Files/${PROJECT_NAME}` | Base directory |
| Binaries | `CMAKE_INSTALL_BINDIR` | `bin` | Executables, DLLs |
| Libraries | `CMAKE_INSTALL_LIBDIR` | `lib` | Static libs, import libs |
| Headers | `CMAKE_INSTALL_INCLUDEDIR` | `include` | Public headers |
| CMake files | - | `lib/cmake/<name>` | Package config files |

### Best Practices

1. **Always use DESTINATION keywords**: Be explicit about where files go
2. **Use FILE_SET for headers**: Modern CMake (3.23+) way to install headers
3. **Export your targets**: Enable `find_package()` support
4. **Test your installation**: Try using your library from another project
5. **Don't install private files**: Keep build artifacts (`.obj`, `.pdb`) out of install tree

### Shared vs Header-Only vs Module Libraries

| Feature | Shared Library (mylib) | Header-Only (mathutils) | Module Library (greetmodule) |
|---------|------------------------|-------------------------|------------------------------|
| CMake type | `add_library(mylib)` | `add_library(mathutils INTERFACE)` | `add_library(greetmodule)` |
| Source files | `.cpp` and `.h` | Only `.h` | `.cppm` (module interface) |
| Build artifact | `.dll`, `.lib` | None | `.dll/.lib` + `.ifc` (module cache) |
| Install files | Headers + binaries | Headers only | Module files + binaries |
| Link type | Runtime linking | Compile-time integration | Compiled module imports |
| Distribution | Must ship DLL | Only ship headers | Ship module interface + binary |
| Include/Import | `#include <mylib.h>` | `#include <mathutils.h>` | `import greetings;` |
| Recompilation | Headers recompiled | Templates recompiled | Module cached, no recompile |
| Encapsulation | Medium | Weak (all visible) | Strong (only exports visible) |
| Build time | Medium | Slow (recompile each TU) | Fast (module compiled once) |
| C++ Standard | Any | Any | C++20+ |
| Use case | Large code, hide implementation | Small utilities, templates | Modern modular code |

## Understanding C++20 Modules

### What are C++20 Modules?

C++20 modules are a new way to organize C++ code that replaces traditional header files with a more efficient, encapsulated approach.

**Key Benefits:**
1. **Faster builds**: Modules are compiled once and cached (`.ifc` files)
2. **Strong encapsulation**: Only explicitly exported symbols are visible
3. **No include guards**: Modules are imported once, automatically
4. **Better dependency tracking**: CMake knows exact module dependencies
5. **Avoid macro pollution**: Module internals don't leak

### Module vs Header Comparison

```cpp
// Traditional Header (.h)
#ifndef MYLIB_H
#define MYLIB_H

#include <string>
#include <vector>

namespace mylib {
    void function1();
    void function2();
}

#endif
```

```cpp
// C++20 Module (.cppm)
module;                        // Global module fragment

#include <string>              // For implementation
#include <vector>

export module mylib;           // Module declaration

export namespace mylib {       // Only exports are visible
    void function1();
    void function2();
}
// No include guards needed!
// Private helpers not visible to importers
```

**Usage:**
```cpp
// Old way
#include <mylib.h>

// New way
import mylib;
```

### Module Files in This Project

[src/greetmodule/greetings.cppm](src/greetmodule/greetings.cppm) demonstrates:
- Module interface unit with `export module greetings;`
- Global module fragment for includes
- Exported namespace with public API
- Enums for type-safe parameters
- Modern C++ features (`std::format`, `[[nodiscard]]`)

### CMake Support for Modules

[src/greetmodule/CMakeLists.txt](src/greetmodule/CMakeLists.txt) shows:
```cmake
# Add module source files
target_sources(greetmodule
    PUBLIC
        FILE_SET CXX_MODULES        # Tell CMake these are modules
        BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}
        FILES greetings.cppm
)

# Enable module scanning
set(CMAKE_EXPERIMENTAL_CXX_MODULE_CMAKE_API "...")
set(CMAKE_EXPERIMENTAL_CXX_MODULE_DYNDEP ON)
```

**Key differences from headers:**
- Use `FILE_SET CXX_MODULES` instead of `FILE_SET HEADERS`
- CMake automatically scans module dependencies
- No separate `.cpp` file needed for module interface
- Compiler generates `.ifc` (interface cache) files

### Module Build Process

1. **Configure**: CMake scans for module dependencies
2. **Compile modules**: Creates `.ifc` cache files (fast)
3. **Compile consumers**: Import modules (fast, uses cache)
4. **Link**: Same as traditional builds

### Using Modules in Your Code

[src/main.cpp](src/main.cpp) demonstrates module usage:
```cpp
#include <iostream>              // Old style for standard library
#include "mylib/mylib.h"         // Old style for legacy code

import greetings;                // New style for modules!

int main() {
    // Use module functions
    std::cout << greetings::say_hello("World") << "\n";
    std::cout << greetings::get_version() << "\n";
    return 0;
}
```

### Module Installation

Modules are installed similarly to headers:
```cmake
install(TARGETS greetmodule
    FILE_SET CXX_MODULES           # Install module interface files
        DESTINATION include/greetmodule
)
```

Installed files include:
- `.cppm` module interface files
- `.ifc` pre-compiled module caches (optional, compiler-specific)
- `.dll/.lib` binaries (if not header-only module)

### Module Toolchain Support

| Compiler | Version | Module Support | Notes |
|----------|---------|----------------|-------|
| **MSVC** | VS 2022 (17.0+) | ✅ Full | Use `/std:c++20` and `/experimental:module` |
| **GCC** | 11+ | ⚠️ Partial | Use `-fmodules-ts`, evolving support |
| **Clang** | 16+ | ⚠️ Partial | Experimental, improving rapidly |

**Current Status (2026)**: MSVC has the best C++20 module support on Windows.

### Module Best Practices

1. **Use `.cppm` extension**: Clear indication of module files
2. **One module per library**: Don't mix traditional headers and modules in same target
3. **Export selectively**: Only export what consumers need
4. **Module names match targets**: `export module greetings` for `greetmodule` target
5. **Test with modules disabled**: Ensure graceful fallback for older toolchains
6. **Document module interface**: Clear API documentation even with strong encapsulation

### Gradual Migration Strategy

You can mix traditional headers and modules:

1. **Phase 1**: Keep existing code with headers (mylib, mathutils)
2. **Phase 2**: Add new code as modules (greetmodule)
3. **Phase 3**: Migrate legacy code to modules gradually
4. **Phase 4**: Full module-based codebase

This project demonstrates Phase 2: using headers and modules together.

## Project Features Demonstrated

This project showcases various CMake features:
- Modern CMake (4.2.1) target-based approach
- Shared library creation with proper exports (`mylib`)
- Header-only library with INTERFACE targets (`mathutils`)
- **C++20 modules with FILE_SET CXX_MODULES** (`greetmodule`)
- Target aliases and namespaces (`mylib::mylib`, `mathutils::mathutils`, `greetmodule::greetmodule`)
- Generator expressions for build/install interface
- CMake presets for easy configuration
- CTest integration with custom test targets
- **Installation rules and export targets** (`install()` with `EXPORT`)
- Multi-configuration generators (Debug/Release/RelWithDebInfo/MinSizeRel)
- Custom targets and commands (`print-config`, `run-tests`)
- Compiler-specific settings (MSVC runtime library, module flags)
- FILE_SET HEADERS for modern header management
- FILE_SET CXX_MODULES for C++20 module management
- target_sources() with PRIVATE/PUBLIC keywords

## License

This is an educational project for learning CMake.
