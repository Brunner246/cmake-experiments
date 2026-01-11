# Custom triplet for Windows x64 with dynamic runtime
# Based on x64-windows but with customizations for this project

set(VCPKG_TARGET_ARCHITECTURE x64)
set(VCPKG_CRT_LINKAGE dynamic)
set(VCPKG_LIBRARY_LINKAGE dynamic)

set(VCPKG_CMAKE_SYSTEM_NAME Windows)
set(VCPKG_PLATFORM_TOOLSET_VERSION 143)  # Visual Studio 2022

# C++ Standard
set(VCPKG_CXX_STANDARD 20)

# Compiler flags
set(VCPKG_CXX_FLAGS "/std:c++20 /experimental:module")
set(VCPKG_C_FLAGS "")

# Build type specific flags
set(VCPKG_CXX_FLAGS_DEBUG "/MDd /Zi /Ob0 /Od /RTC1")
set(VCPKG_CXX_FLAGS_RELEASE "/MD /O2 /Ob2 /DNDEBUG")
