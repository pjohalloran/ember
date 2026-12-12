# ember
Hobbiyst game programming experiments.

## Build
ember builds with CMake. Dependencies come from vcpkg (manifest mode, `vcpkg.json`). Presets in `CMakePresets.json` pick the generator for each platform.

### Tools
- cmake 3.25 or newer (https://cmake.org) and a C++20 compiler.
- vcpkg, as a full clone (not shallow): `git clone https://github.com/microsoft/vcpkg ~/vcpkg`, then run its `bootstrap-vcpkg.sh` (`bootstrap-vcpkg.bat` on Windows) and set `VCPKG_ROOT` to the folder.
- Clone the repository with submodules (string_id, Remotery): `git clone --recursive git@github.com:pjohalloran/ember.git`, or run `git submodule update --init` after a normal clone.

### macOS (https://brew.sh)
- `brew install cmake ninja pkgconf`, and install Xcode from the App Store.
- CLion or the terminal: `cmake --preset macos-ninja && cmake --build --preset macos-ninja-debug`, then run `build/macos-ninja/bin/Debug/ember-test`.
- Xcode: `cmake --preset macos-xcode`, then open `build/macos-xcode/ember.xcodeproj`.

### Windows (not tested yet)
- Install Visual Studio 2022 (https://visualstudio.microsoft.com/) with the C++ workload.
- `cmake --preset windows-vs`, then open the solution in `build/windows-vs/`.

### Linux, for example a Steam Machine (not tested yet)
- Install a compiler, `cmake`, `ninja` and the X11 or Wayland development packages glfw needs (see the vcpkg output for the exact packages).
- `cmake --preset linux-ninja && cmake --build --preset linux-ninja-debug`. CLion can open the folder and use the same preset.

## OpenGL Context
Currently, an OpenGL 4.1 Core Context is used, for instructions on how to setup ember to be used with a different OpenGL profile, [see](.ai/rules/opengl-loader.md)

## Uses
- glfw (http://http://www.glfw.org/)
- OpenGL (https://www.opengl.org/)
- flextGL (https://github.com/ginkgo/flextGL)
- loguru (https://github.com/emilk/loguru)
- Remotery (https://github.com/Celtoys/Remotery)
- EASTL (https://github.com/electronicarts/EASTL)
- `std::filesystem`
- string_id (https://github.com/foonathan/string_id)
- sol2 (https://github.com/ThePhD/sol2)
- Lua 5.4 (https://www.lua.org)
- vcpkg (https://vcpkg.io)
