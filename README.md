# ember
Hobbyist game programming experiments.

## Build
ember builds with CMake. Dependencies come from vcpkg (manifest mode, `vcpkg.json`). Presets in `CMakePresets.json` pick the generator for each platform.

### Tools
- cmake 3.25 or newer (https://cmake.org) and a C++20 compiler.
- vcpkg, as a full clone (not shallow): `git clone https://github.com/microsoft/vcpkg ~/vcpkg`, then run its `bootstrap-vcpkg.sh` (`bootstrap-vcpkg.bat` on Windows) and set `VCPKG_ROOT` to the folder.
- Clone with a plain `git clone git@github.com:pjohalloran/ember.git`.
- Optional, to look at profiler data: the Tracy viewer, which must match the client version (0.15.0 at the current vcpkg baseline). macOS: `brew install tracy`. Windows: the release zip from https://github.com/wolfpld/tracy/releases. Linux: your distro package or build it from source. Or build it with vcpkg: `vcpkg install tracy[gui-tools]`. None of these were tested. See [`.ai/rules/build-and-test.md`](.ai/rules/build-and-test.md#profiling).

### macOS (https://brew.sh)
- `brew install cmake ninja pkgconf`, and install Xcode from the App Store.
- CLion or the terminal: `cmake --preset macos-ninja && cmake --build --preset macos-ninja-debug`, then run `build/macos-ninja/bin/Debug/ember-test`.
- CLion started from the Dock does not see `VCPKG_ROOT`: copy `CMakeUserPresets.json.example` to `CMakeUserPresets.json` and set the path (details in [`.ai/rules/build-and-test.md`](.ai/rules/build-and-test.md#opening-in-clion)).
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
glfw, OpenGL (glad), loguru, Tracy, EASTL, `std::filesystem`, sol2 and Lua, with vcpkg for packages. Versions, sources and the rules for adding one are in [`.ai/rules/dependencies.md`](.ai/rules/dependencies.md). Agents: start at [`AGENTS.md`](AGENTS.md).
