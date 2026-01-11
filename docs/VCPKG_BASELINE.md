# vcpkg Baseline Workflow

This document explains how to work with vcpkg baselines to guarantee reproducible builds.

## What is a Baseline?

A **baseline** is a Git commit hash from the official [vcpkg repository](https://github.com/microsoft/vcpkg) that represents a snapshot of all available package versions at a specific point in time.

**Benefits:**
- 🔒 **Reproducible Builds** - Same versions on all developer machines
- 📅 **Version Control** - Traceable history of used package versions
- 🛡️ **Stability** - No unexpected breaking changes from automatic updates

## Step-by-Step: Creating a Baseline

### 1. Find the Current vcpkg Git Hash

```powershell
# Navigate to your vcpkg installation
cd $env:VCPKG_ROOT

# Show the current commit hash (baseline)
git rev-parse HEAD
```

**Example output:**
```
c8696863d371ab7f46545af4d66d57aaf1068d43
```

### 2. Add the Baseline to vcpkg.json

Open `vcpkg.json` and add the `builtin-baseline`:

```json
{
  "name": "my-project",
  "version": "1.0.0",
  "builtin-baseline": "c8696863d371ab7f46545af4d66d57aaf1068d43",
  "dependencies": [
    "fmt",
    "spdlog"
  ]
}
```

**⚠️ Important:** 
- The `builtin-baseline` must come **before** the `dependencies`
- Use a complete 40-character Git hash
- Never use `"latest"` in production code

### 3. Test the Configuration

```powershell
# Delete old vcpkg installation (optional)
Remove-Item -Recurse -Force vcpkg_installed

# Reconfigure
cmake --preset vs2022-amd64-vcpkg --fresh

# Build
cmake --build --preset vs2022-vcpkg-debug
```

## Advanced Baseline Strategies

### Choose a Baseline with a Specific Date

If you want package versions from a specific date:

```powershell
cd $env:VCPKG_ROOT

# Find commit from December 1, 2024
git log --before="2024-12-01" --format="%H" -1

# Or with more details
git log --before="2024-12-01" --format="%H %ci %s" -1
```

**Example output:**
```
a1b2c3d4e5f6... 2024-11-28 10:34:15 +0000 Update port xyz
```

Use the hash in your `vcpkg.json`:

```json
{
  "builtin-baseline": "a1b2c3d4e5f6..."
}
```

### Combine Baseline with Version Constraints

```json
{
  "name": "myproject",
  "version": "1.0.0",
  "builtin-baseline": "c8696863d371ab7f46545af4d66d57aaf1068d43",
  "dependencies": [
    {
      "name": "fmt",
      "version>=": "10.0.0"
    },
    {
      "name": "spdlog",
      "version>=": "1.12.0"
    }
  ]
}
```

**Explanation:**
- `builtin-baseline`: Defines default versions for all packages
- `version>=`: Requests a minimum version (overrides baseline if lower)

### Force a Specific Version with Override

```json
{
  "name": "myproject",
  "builtin-baseline": "c8696863d371ab7f46545af4d66d57aaf1068d43",
  "dependencies": [
    "fmt",
    "nlohmann-json"
  ],
  "overrides": [
    {
      "name": "fmt",
      "version": "10.1.1"
    }
  ]
}
```

This forces exactly version 10.1.1 of fmt, regardless of the baseline.

## Updating the Baseline

### Why Update?

- 🆕 New features in packages
- 🐛 Bug fixes in dependencies
- 🔒 Security updates
- ➕ Add new packages

### Update Process

```powershell
# 1. Update vcpkg repository
cd $env:VCPKG_ROOT
git pull

# 2. Show new commits (optional)
git log --oneline -10

# 3. Get new baseline
$newBaseline = git rev-parse HEAD
Write-Host "New baseline: $newBaseline"

# 4. Back to project
cd C:\Users\brunn\source\cmake-experiments

# 5. Update vcpkg.json (manually or with script)
# Replace the old hash with $newBaseline

# 6. Test the new versions
Remove-Item -Recurse -Force vcpkg_installed -ErrorAction SilentlyContinue
cmake --preset vs2022-amd64-vcpkg --fresh
cmake --build --preset vs2022-vcpkg-debug

# 7. Test your application
.\out\build\vs2022-amd64\bin\Debug\cmaker_d.exe
```

### Automated Baseline Update Script

Create `update-baseline.ps1`:

```powershell
# Update vcpkg baseline
param(
    [string]$VcpkgRoot = $env:VCPKG_ROOT,
    [string]$ManifestFile = "vcpkg.json"
)

# Update vcpkg
Write-Host "Updating vcpkg repository..." -ForegroundColor Cyan
Push-Location $VcpkgRoot
git pull
$newBaseline = git rev-parse HEAD
$commitDate = git log -1 --format="%ci"
Pop-Location

Write-Host "New baseline: $newBaseline" -ForegroundColor Green
Write-Host "Commit date: $commitDate" -ForegroundColor Green

# Update vcpkg.json
$manifest = Get-Content $ManifestFile -Raw | ConvertFrom-Json
$oldBaseline = $manifest.'builtin-baseline'
$manifest.'builtin-baseline' = $newBaseline
$manifest | ConvertTo-Json -Depth 10 | Set-Content $ManifestFile

Write-Host "Updated $ManifestFile" -ForegroundColor Green
Write-Host "  Old baseline: $oldBaseline" -ForegroundColor Yellow
Write-Host "  New baseline: $newBaseline" -ForegroundColor Green

# Clean and rebuild
Write-Host "Cleaning vcpkg cache..." -ForegroundColor Cyan
Remove-Item -Recurse -Force vcpkg_installed -ErrorAction SilentlyContinue

Write-Host "Done! Run 'cmake --preset vs2022-amd64-vcpkg --fresh' to apply changes." -ForegroundColor Green
```

Usage:

```powershell
.\update-baseline.ps1
```

## Best Practices

### ✅ DO

1. **Always use a specific baseline**
   ```json
   "builtin-baseline": "c8696863d371ab7f46545af4d66d57aaf1068d43"
   ```

2. **Commit vcpkg.json and vcpkg-configuration.json**
   ```powershell
   git add vcpkg.json vcpkg-configuration.json
   git commit -m "chore: update vcpkg baseline to 2024-12-01"
   ```

3. **Document baseline updates in commit messages**
   ```
   chore: update vcpkg baseline
   
   - Updated from abc123... to def456...
   - Includes fmt 10.2.0 with bug fixes
   - spdlog updated to 1.13.0
   ```

4. **Test after every baseline update**
   - Build in all configurations (Debug/Release)
   - Run unit tests
   - Test the application manually

### ❌ DON'T

1. **Never use `"latest"`**
   ```json
   // ❌ Bad - not reproducible
   "builtin-baseline": "latest"
   
   // ✅ Good - specific hash
   "builtin-baseline": "c8696863d371ab7f46545af4d66d57aaf1068d43"
   ```

2. **Don't keep outdated baselines without reason**
   - Update regularly for security patches
   - But test before committing

3. **Don't commit vcpkg_installed/**
   ```gitignore
   # .gitignore
   vcpkg_installed/
   ```

## Troubleshooting

### Problem: "error: builtin-baseline is not a valid commit"

**Solution:**
```powershell
# Update vcpkg
cd $env:VCPKG_ROOT
git pull

# Or checkout specific commit
git checkout c8696863d371ab7f46545af4d66d57aaf1068d43
```

### Problem: "error: package version X not available"

**Reason:** The baseline doesn't contain the desired package version.

**Solutions:**

1. **Use a newer baseline:**
   ```json
   "builtin-baseline": "NEWER_COMMIT_HASH"
   ```

2. **Use override:**
   ```json
   "overrides": [
     {
       "name": "problematic-package",
       "version": "2.0.0"
     }
   ]
   ```

### Problem: "different versions for same dependency"

**Reason:** Transitive dependencies have version conflicts.

**Solution with overrides:**
```json
{
  "dependencies": ["package-a", "package-b"],
  "overrides": [
    {
      "name": "common-dependency",
      "version": "1.5.0"
    }
  ]
}
```

### Problem: Build errors after baseline update

**Steps:**

1. **Clear cache:**
   ```powershell
   Remove-Item -Recurse -Force vcpkg_installed
   Remove-Item -Recurse -Force out
   ```

2. **Reconfigure:**
   ```powershell
   cmake --preset vs2022-amd64-vcpkg --fresh
   ```

3. **If problems persist - rollback baseline:**
   ```json
   "builtin-baseline": "PREVIOUS_WORKING_HASH"
   ```

## Useful Commands

```powershell
# Show baseline info
cd $env:VCPKG_ROOT
git log -1 $(Get-Content ..\cmake-experiments\vcpkg.json | ConvertFrom-Json).'builtin-baseline'

# Compare two baselines
git log --oneline OLD_HASH..NEW_HASH

# Search for package in history
git log --all --oneline -- ports/fmt/

# List all available versions of a package
vcpkg x-history fmt
```

## Additional Resources

- [vcpkg Versioning Documentation](https://learn.microsoft.com/en-us/vcpkg/users/versioning)
- [vcpkg Manifest Mode](https://learn.microsoft.com/en-us/vcpkg/users/manifests)
- [vcpkg GitHub Repository](https://github.com/microsoft/vcpkg)

