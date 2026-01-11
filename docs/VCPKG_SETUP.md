# vcpkg Setup Instructions

This project uses [vcpkg](https://github.com/microsoft/vcpkg) for C++ package management.

## Prerequisites

### 1. Install vcpkg

If you haven't already installed vcpkg:

```powershell
# Clone vcpkg repository
cd C:\
git clone https://github.com/microsoft/vcpkg
cd vcpkg

# Bootstrap vcpkg
.\bootstrap-vcpkg.bat

# Add vcpkg to PATH (optional but recommended)
# Add C:\vcpkg to your system PATH environment variable
```

### 2. Set Environment Variable

Set the `VCPKG_ROOT` environment variable:

```powershell
# PowerShell (current session)
$env:VCPKG_ROOT = "C:\vcpkg"

# Or set it permanently in System Environment Variables
[System.Environment]::SetEnvironmentVariable("VCPKG_ROOT", "C:\vcpkg", [System.EnvironmentVariableTarget]::User)
```

Alternatively, you can specify the vcpkg root in your CMake command:
```powershell
cmake --preset vs2022-amd64-vcpkg -DCMAKE_TOOLCHAIN_FILE=C:\vcpkg\scripts\buildsystems\vcpkg.cmake
```

## Project Structure

```
cmake-experiments/
├── vcpkg.json                          # Manifest file - defines dependencies
├── vcpkg-configuration.json            # Configuration file - registry settings
├── triplets/
│   ├── x64-windows-dynamic.cmake       # Custom triplet: dynamic linking
│   └── x64-windows-static.cmake        # Custom triplet: static linking
└── cmake/
    └── VcpkgHelpers.cmake              # Helper functions for vcpkg
```

## vcpkg.json - Manifest File Explained

The `vcpkg.json` file is the heart of vcpkg's manifest mode. It declares all project dependencies and their configurations.

### Basic Structure

```json
{
  "name": "cmaker",                      // Project name (lowercase, no spaces)
  "version": "0.1.0",                    // Project version
  "description": "Project description",   // Optional description
  "homepage": "https://...",              // Optional homepage URL
  "license": "MIT",                       // Optional license
  "builtin-baseline": "abc123...",        // Git commit hash for version pinning
  "dependencies": [...],                  // Required packages
  "features": {...},                      // Optional features
  "overrides": [...]                      // Version overrides
}
```

### Dependencies

The `dependencies` array lists all packages your project needs:

```json
{
  "dependencies": [
    "fmt",                               // Simple dependency (uses baseline version)
    "spdlog",                            // Another simple dependency
    {
      "name": "boost",                   // Package with features
      "features": ["filesystem", "system"]
    },
    {
      "name": "opencv",                  // Package with version constraint
      "version>=": "4.5.0"               // Minimum version required
    },
    {
      "name": "zlib",                    // Platform-specific dependency
      "platform": "windows"              // Only install on Windows
    }
  ]
}
```

**Version constraints:**
- `"version>="`: Minimum version
- `"version<="`: Maximum version
- No constraint: Uses the version from `builtin-baseline`

### Features

**Features** are optional, conditional dependency groups that can be enabled or disabled. They allow you to:
- Keep core dependencies minimal
- Add optional functionality without bloating the base project
- Enable different configurations (testing, debugging, production)

```json
{
  "features": {
    "testing": {
      "description": "Enable testing support",
      "dependencies": [
        "gtest",                         // Google Test framework
        "gmock"                          // Google Mock
      ]
    },
    "networking": {
      "description": "Enable networking features",
      "dependencies": [
        "asio",
        "openssl"
      ]
    },
    "gui": {
      "description": "Enable GUI support",
      "dependencies": [
        "qt5",
        {
          "name": "sdl2",
          "features": ["opengl"]
        }
      ]
    }
  }
}
```

**How to use features:**

1. **Enable in CMakeLists.txt:**
   ```cmake
   # Enable specific features before find_package
   set(VCPKG_MANIFEST_FEATURES "testing;networking")
   ```

2. **Enable via command line:**
   ```powershell
   cmake -DVCPKG_MANIFEST_FEATURES="testing;gui" --preset vs2022-amd64-vcpkg
   ```

3. **Enable in CMakePresets.json:**
   ```json
   {
     "cacheVariables": {
       "VCPKG_MANIFEST_FEATURES": "testing;networking"
     }
   }
   ```

**Example use cases:**
- `testing`: Only install test frameworks when running tests
- `benchmarking`: Performance libraries for benchmarks
- `docs`: Documentation generation tools
- `dev`: Development-only tools (linters, formatters)

### Overrides

**Overrides** force specific package versions, ignoring the baseline and dependency constraints. Use them to:
- Fix version conflicts between dependencies
- Pin a specific version for compatibility
- Work around bugs in specific versions

```json
{
  "overrides": [
    {
      "name": "fmt",
      "version": "10.1.1"               // Force exactly this version
    },
    {
      "name": "zlib",
      "version": "1.2.13"               // Override for all dependencies
    }
  ]
}
```

**When to use overrides:**

1. **Conflict resolution:**
   ```json
   // Package A needs fmt >= 9.0
   // Package B needs fmt >= 10.0
   // Override to satisfy both
   "overrides": [
     { "name": "fmt", "version": "10.2.0" }
   ]
   ```

2. **Bug workarounds:**
   ```json
   // Version 2.1.0 has a critical bug
   "overrides": [
     { "name": "problematic-lib", "version": "2.0.5" }
   ]
   ```

3. **Security patches:**
   ```json
   // Force updated version with security fix
   "overrides": [
     { "name": "openssl", "version": "3.1.4" }
   ]
   ```

**⚠️ Warning:** Overrides can break dependency compatibility. Use sparingly and test thoroughly.

### Complete Example

```json
{
  "name": "myapp",
  "version": "2.0.0",
  "description": "My application with vcpkg",
  "license": "MIT",
  "builtin-baseline": "c8696863d371ab7f46545af4d66d57aaf1068d43",
  
  "dependencies": [
    "fmt",
    "spdlog",
    {
      "name": "boost",
      "features": ["filesystem", "thread"]
    }
  ],
  
  "features": {
    "testing": {
      "description": "Unit testing support",
      "dependencies": ["gtest", "benchmark"]
    },
    "networking": {
      "description": "Network functionality",
      "dependencies": ["asio", "openssl"]
    }
  },
  
  "overrides": [
    {
      "name": "zlib",
      "version": "1.2.13"
    }
  ]
}
```

## vcpkg-configuration.json - Registry Configuration

The `vcpkg-configuration.json` file configures where vcpkg gets its packages from. It's separate from `vcpkg.json` to allow different registry setups across projects.

### Purpose

- Define which package registries to use
- Configure custom/private registries
- Set up registry overlays
- Control package sources and versions

### Basic Structure

```json
{
  "$schema": "https://raw.githubusercontent.com/microsoft/vcpkg-tool/main/docs/vcpkg-configuration.schema.json",
  "default-registry": {
    "kind": "git",
    "repository": "https://github.com/microsoft/vcpkg",
    "baseline": "latest"
  },
  "registries": []
}
```

### Default Registry

The `default-registry` is where vcpkg looks for packages by default:

```json
{
  "default-registry": {
    "kind": "git",                                          // Registry type
    "repository": "https://github.com/microsoft/vcpkg",     // Official vcpkg repo
    "baseline": "latest"                                    // Use latest commit
  }
}
```

**Registry types:**
- `"git"`: Git repository (most common)
- `"builtin"`: Built-in vcpkg registry
- `"filesystem"`: Local filesystem path

### Custom Registries

You can add custom or private registries for proprietary packages:

```json
{
  "default-registry": {
    "kind": "git",
    "repository": "https://github.com/microsoft/vcpkg"
  },
  "registries": [
    {
      "kind": "git",
      "repository": "https://github.com/mycompany/vcpkg-registry",
      "baseline": "abc123...",
      "packages": ["mylib", "internal-tool"]              // Only these packages
    },
    {
      "kind": "filesystem",
      "path": "C:/custom-ports",
      "packages": ["experimental-lib"]
    }
  ]
}
```

**How it works:**
1. vcpkg checks `registries` for specific packages first
2. If not found, falls back to `default-registry`
3. First matching registry is used

### Registry Overlays

Overlays let you override packages from the default registry:

```json
{
  "default-registry": {
    "kind": "git",
    "repository": "https://github.com/microsoft/vcpkg"
  },
  "registries": [
    {
      "kind": "git",
      "repository": "https://github.com/myorg/custom-fmt",
      "baseline": "def456...",
      "packages": ["fmt"]                                 // Override fmt package
    }
  ]
}
```

### Real-World Examples

#### 1. Company with Private Packages

```json
{
  "default-registry": {
    "kind": "git",
    "repository": "https://github.com/microsoft/vcpkg",
    "baseline": "c8696863d371ab7f46545af4d66d57aaf1068d43"
  },
  "registries": [
    {
      "kind": "git",
      "repository": "https://github.com/acmecorp/vcpkg-ports",
      "baseline": "xyz789...",
      "packages": [
        "acme-core",
        "acme-networking",
        "acme-ui"
      ]
    }
  ]
}
```

#### 2. Development with Local Ports

```json
{
  "default-registry": {
    "kind": "builtin"
  },
  "registries": [
    {
      "kind": "filesystem",
      "path": "${sourceDir}/custom-ports",
      "packages": ["experimental-feature"]
    }
  ]
}
```

#### 3. Forked Package Versions

```json
{
  "default-registry": {
    "kind": "git",
    "repository": "https://github.com/microsoft/vcpkg"
  },
  "registries": [
    {
      "kind": "git",
      "repository": "https://github.com/myorg/vcpkg-fork",
      "baseline": "bug-fix-branch",
      "packages": ["problematic-lib"]                     // Use our fixed version
    }
  ]
}
```

### When to Use vcpkg-configuration.json

**You need it when:**
- ✅ Using private/internal packages
- ✅ Testing custom package ports
- ✅ Using forked versions of packages
- ✅ Working with multiple registries
- ✅ Developing vcpkg ports locally

**You don't need it when:**
- ❌ Only using official vcpkg packages
- ❌ Simple projects with standard dependencies
- ❌ Default vcpkg behavior is sufficient

### Configuration Hierarchy

vcpkg looks for configurations in this order:
1. Project `vcpkg-configuration.json`
2. User-wide configuration (rare)
3. Built-in defaults

### Best Practices

1. **Commit both files:**
   ```powershell
   git add vcpkg.json vcpkg-configuration.json
   ```

2. **Use specific baselines:**
   ```json
   "baseline": "c8696863d371ab7f46545af4d66d57aaf1068d43"
   // Not: "baseline": "latest"
   ```

3. **Document custom registries:**
   ```json
   // vcpkg-configuration.json
   {
     // Using custom registry for internal packages
     // Contact: devops@company.com
     "registries": [...]
   }
   ```

4. **Test registry changes:**
   ```powershell
   Remove-Item -Recurse vcpkg_installed
   cmake --preset vs2022-amd64-vcpkg --fresh
   ```

## Triplets

Triplets define how packages are built. This project includes two custom triplets:

### x64-windows-dynamic
- **CRT Linkage:** Dynamic (`/MD`, `/MDd`)
- **Library Linkage:** Dynamic (DLLs)
- **Use Case:** Standard development, faster builds, smaller executables

### x64-windows-static
- **CRT Linkage:** Static (`/MT`, `/MTd`)
- **Library Linkage:** Static (LIBs)
- **Use Case:** Standalone executables, deployment without dependencies

## CMake Presets

The project provides several presets with vcpkg integration:

### With vcpkg:
```powershell
# Configure with vcpkg (dynamic libraries)
cmake --preset vs2022-amd64-vcpkg

# Configure with vcpkg (static libraries)
cmake --preset vs2022-amd64-static-vcpkg

# Build
cmake --build --preset vs2022-vcpkg-debug
cmake --build --preset vs2022-vcpkg-release
```

### Without vcpkg (default):
```powershell
cmake --preset vs2022-amd64
cmake --build --preset vs2022-amd64-debug
```

## Adding Dependencies

### 1. Edit vcpkg.json

Add packages to the `dependencies` array:

```json
{
  "name": "cmaker",
  "version": "0.1.0",
  "builtin-baseline": "c8696863d371ab7f46545af4d66d57aaf1068d43",
  "dependencies": [
    "fmt",
    "spdlog",
    {
      "name": "boost",
      "features": ["filesystem", "system"]
    }
  ],
  "features": {
    "testing": {
      "description": "Enable testing frameworks",
      "dependencies": ["gtest", "gmock"]
    }
  }
}
```

**Important:** The `builtin-baseline` must be present and should be a valid Git commit hash from the vcpkg repository.

### 2. Enable Features (Optional)

If you defined features, enable them in CMake:

**In CMakeLists.txt:**
```cmake
# Enable before any find_package() calls
set(VCPKG_MANIFEST_FEATURES "testing")
```

**Or in CMakePresets.json:**
```json
{
  "cacheVariables": {
    "VCPKG_MANIFEST_FEATURES": "testing"
  }
}
```

**Or via command line:**
```powershell
cmake -DVCPKG_MANIFEST_FEATURES="testing" --preset vs2022-amd64-vcpkg
```

### 2. Use in CMakeLists.txt

```cmake
# Find the package
find_package(fmt CONFIG REQUIRED)

# Link against your target
target_link_libraries(mytarget PRIVATE fmt::fmt)
```

Or use the helper function:

```cmake
include(VcpkgHelpers)

target_link_vcpkg_package(
    TARGET mytarget
    PACKAGE fmt
    LINK_LIBRARIES fmt::fmt
)
```

## Quick Reference

### vcpkg.json Fields

| Field | Purpose | Required | Example |
|-------|---------|----------|---------|
| `name` | Project identifier | ✅ | `"my-project"` |
| `version` | Project version | ✅ | `"1.0.0"` |
| `builtin-baseline` | Version pinning | ✅ | `"abc123..."` |
| `dependencies` | Required packages | ❌ | `["fmt", "spdlog"]` |
| `features` | Optional features | ❌ | `{"testing": {...}}` |
| `overrides` | Version overrides | ❌ | `[{"name": "fmt", ...}]` |
| `description` | Project description | ❌ | `"My application"` |
| `license` | License type | ❌ | `"MIT"` |

### Common Commands

```powershell
# Search for packages
vcpkg search <package-name>

# Show package info
vcpkg show <package-name>

# List installed packages
vcpkg list

# Update vcpkg
cd $env:VCPKG_ROOT
git pull
.\bootstrap-vcpkg.bat

# Clear cache
Remove-Item -Recurse -Force vcpkg_installed

# Rebuild from scratch
cmake --preset vs2022-amd64-vcpkg --fresh
```

## Manifest Mode

This project uses **manifest mode** (vcpkg.json). Benefits:

- ✅ Declarative dependency management
- ✅ Version control friendly
- ✅ Reproducible builds
- ✅ Per-project dependency isolation

Dependencies are automatically installed during CMake configuration.

## Baseline (Version Pinning)

### What is a Baseline?

A **baseline** is a Git commit hash from the vcpkg repository that locks the versions of all available packages at a specific point in time. This guarantees reproducible builds across different machines and time periods.

### Creating a Baseline in the Manifest File

#### 1. Find the Current Baseline

```powershell
# Navigate to your vcpkg directory
cd $env:VCPKG_ROOT

# Show the current Git commit hash
git rev-parse HEAD
# Example output: c8696863d371ab7f46545af4d66d57aaf1068d43

# Optional: Show the commit date
git log -1 --format="%H %ci"
```

#### 2. Add Baseline to vcpkg.json

```json
{
  "name": "cmaker",
  "version": "0.1.0",
  "builtin-baseline": "c8696863d371ab7f46545af4d66d57aaf1068d43",
  "dependencies": [
    "fmt",
    "spdlog"
  ]
}
```

**Important:** The baseline must be declared **before** the dependencies!

#### 3. Select a Baseline from a Specific Date

```powershell
# Find commit hash for a specific date
cd $env:VCPKG_ROOT
git log --before="2024-12-01" --format="%H" -1

# Or show commits with dates
git log --oneline --date=short --format="%h %ad %s" --since="2024-11-01" --until="2024-12-01"
```

### Examples

#### Using the Latest Baseline

```json
{
  "builtin-baseline": "c8696863d371ab7f46545af4d66d57aaf1068d43"
}
```

This corresponds to the latest version from the vcpkg repository at the time of this commit.

#### Overriding Specific Package Versions

```json
{
  "name": "myproject",
  "builtin-baseline": "c8696863d371ab7f46545af4d66d57aaf1068d43",
  "dependencies": [
    "fmt",
    {
      "name": "spdlog",
      "version>=": "1.12.0"
    }
  ],
  "overrides": [
    {
      "name": "fmt",
      "version": "10.1.1"
    }
  ]
}
```

**Explanation:**
- `builtin-baseline`: Sets default versions for all packages
- `version>=`: Minimum version for spdlog
- `overrides`: Forces a specific version for fmt

### Updating the Baseline

```powershell
# 1. Update vcpkg itself
cd $env:VCPKG_ROOT
git pull

# 2. Get new baseline
git rev-parse HEAD

# 3. Update vcpkg.json with the new hash
# (Manually or with a script)

# 4. Test the new versions
cd C:\Users\brunn\source\cmake-experiments
cmake --preset vs2022-amd64-vcpkg --fresh
cmake --build --preset vs2022-vcpkg-debug
```

### Best Practices

1. **Always use a specific baseline** - Never use `"latest"` in production code
2. **Commit the baseline** - The vcpkg.json should be in your Git repository
3. **Document baseline updates** - Mention in commit messages why it was updated
4. **Test after updates** - Test all builds after changing the baseline

### Troubleshooting

#### Error: "baseline is not a valid commit"

```powershell
# Ensure vcpkg is up to date
cd $env:VCPKG_ROOT
git pull
```

#### Error: "package version not available in baseline"

The desired package version doesn't exist in this baseline. Options:
- Use a newer baseline
- Use `overrides` to force a specific version
- Use `version>=` for a minimum version

#### Rolling Back a Baseline

```json
{
  "builtin-baseline": "PREVIOUS_COMMIT_HASH"
}
```

Then:
```powershell
# Clear vcpkg cache
Remove-Item -Recurse -Force vcpkg_installed
cmake --preset vs2022-amd64-vcpkg --fresh
```

## Custom Triplet Usage

### In CMakePresets.json:
```json
{
  "cacheVariables": {
    "VCPKG_TARGET_TRIPLET": "x64-windows-dynamic",
    "VCPKG_OVERLAY_TRIPLETS": "${sourceDir}/triplets"
  }
}
```

### From Command Line:
```powershell
cmake -B build -S . ^
  -DCMAKE_TOOLCHAIN_FILE=%VCPKG_ROOT%/scripts/buildsystems/vcpkg.cmake ^
  -DVCPKG_TARGET_TRIPLET=x64-windows-static ^
  -DVCPKG_OVERLAY_TRIPLETS=./triplets
```

## Troubleshooting

### vcpkg not found
- Verify `VCPKG_ROOT` environment variable is set
- Ensure vcpkg is bootstrapped (`.\bootstrap-vcpkg.bat`)
- Check PATH includes vcpkg directory

### Package not found
```powershell
# Search for packages
vcpkg search <package-name>

# Install manually for testing
vcpkg install <package-name>:x64-windows
```

### Clear vcpkg cache
```powershell
# Remove installed packages
Remove-Item -Recurse -Force vcpkg_installed

# Reconfigure
cmake --preset vs2022-amd64-vcpkg --fresh
```

### Triplet issues
```powershell
# List available triplets
vcpkg help triplet

# Verify custom triplet
cmake --preset vs2022-amd64-vcpkg -DCMAKE_VERBOSE_MAKEFILE=ON
```

## CMake Helper Functions

The project provides custom functions in [cmake/VcpkgHelpers.cmake](cmake/VcpkgHelpers.cmake):

- `vcpkg_install_package()` - Find and verify package availability
- `print_vcpkg_info()` - Display vcpkg configuration
- `target_link_vcpkg_package()` - Simplified package linking

Example:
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

## CI/CD Integration

For GitHub Actions, see [.github/workflows/build.yml](.github/workflows/build.yml):

```yaml
- name: Setup vcpkg
  uses: lukka/run-vcpkg@v11
  with:
    vcpkgDirectory: '${{ github.workspace }}/vcpkg'
    vcpkgGitCommitId: 'latest'

- name: Configure CMake
  run: cmake --preset vs2022-amd64-vcpkg
```

## Resources

- [vcpkg Documentation](https://vcpkg.io/en/docs/)
- [vcpkg GitHub](https://github.com/microsoft/vcpkg)
- [CMake vcpkg Integration](https://vcpkg.io/en/docs/users/buildsystems/cmake-integration.html)
- [Custom Triplets](https://vcpkg.io/en/docs/users/triplets.html)
