# ember
Hobbyist game programming experiments.

## Build
ember builds with CMake. Dependencies come from vcpkg (manifest mode, `vcpkg.json`). Presets in `CMakePresets.json` pick the generator for each platform.

### Tools
- cmake 3.25 or newer (https://cmake.org) and a C++20 compiler.
- vcpkg, as a full clone (not shallow): `git clone https://github.com/microsoft/vcpkg ~/vcpkg`, then run its `bootstrap-vcpkg.sh` (`bootstrap-vcpkg.bat` on Windows) and set `VCPKG_ROOT` to the folder. The setup scripts (`scripts/unix/setup.sh`, `scripts\windows\setup.bat`) do this for you.
- Clone with a plain `git clone git@github.com:pjohalloran/ember.git`.
- Optional, to look at profiler data: the Tracy viewer, which must match the client version (0.15.0 at the current vcpkg baseline). macOS: `brew install tracy`. Windows: the release zip from https://github.com/wolfpld/tracy/releases. Linux: your distro package or build it from source. Or build it with vcpkg: `vcpkg install tracy[gui-tools]`. None of these were tested. See [`.ai/rules/build-and-test.md`](.ai/rules/build-and-test.md#profiling).

### macOS (https://brew.sh)
- `brew install cmake ninja pkgconf`, and install Xcode from the App Store.
- Terminal: `cmake --preset macos-ninja && cmake --build --preset macos-ninja-debug`, then run `build/macos-ninja/bin/Debug/ember-demo`.
- CLion: open the folder. The default `Debug` profile works if vcpkg is in `~/vcpkg`, and builds into `cmake-build-debug/`. If it failed to configure before, run Tools > CMake > Reset Cache and Reload Project.
- CLion with the presets (Settings > Build, Execution, Deployment > CMake, enable the `macos-ninja` Debug profile) builds into `build/macos-ninja/`, like the terminal. These profiles need `VCPKG_ROOT`: add these lines to `~/.zshrc` (use `$HOME`, a quoted `"~"` does not expand), quit CLion completely, start it again and reload the CMake project:
  ```sh
  export VCPKG_ROOT="$HOME/vcpkg"
  export PATH="$VCPKG_ROOT:$PATH"
  ```
  `Could not find toolchain file /scripts/buildsystems/vcpkg.cmake` means CLion still does not see it; see [other ways to set it](.ai/rules/build-and-test.md#opening-in-clion).
- Xcode: `cmake --preset macos-xcode`, then open `build/macos-xcode/ember.xcodeproj`.

### Windows with Visual Studio (not tested yet)
- Install Visual Studio 2022 (the free Community edition is fine, https://visualstudio.microsoft.com/) with the "Desktop development with C++" workload. Tick "C++ CMake tools for Windows" too, and add the "English language pack" (vcpkg needs it). Install Git for Windows. On an ARM PC (for example Windows 11 ARM in a VM on an Apple Silicon Mac) the same steps work and everything builds for ARM64.
- Open a terminal in the repository and run `scripts\windows\setup.bat`. It checks the tools and clones vcpkg to `%USERPROFILE%\vcpkg`. Then run the `setx VCPKG_ROOT ...` line it prints, and open a new terminal (and restart Visual Studio, it only reads variables at start-up).
- Visual Studio, option 1: `scripts\windows\vs.bat` configures and opens `build\windows-vs\ember.sln`. Choose `ember-demo` as the startup project and press F5.
- Visual Studio, option 2 (Open Folder): File > Open > Folder, pick the repository, then choose the `Windows (Visual Studio 2022)` configuration in the toolbar. The first configure installs the vcpkg packages, which takes a while; watch the Output window.
- Terminal only: `scripts\windows\run.bat` builds and runs the demo, or `cmake --preset windows-vs`, `cmake --build --preset windows-vs-debug`, then `build\windows-vs\bin\Debug\ember-demo.exe`.
- If Visual Studio does not find vcpkg, copy `CMakeUserPresets.json.example` to `CMakeUserPresets.json`, keep the `windows-vs-local` preset and set the path. Visual Studio's own bundled vcpkg does not work: ember needs a full git clone.
- The demo needs OpenGL 4.1. A virtual machine's graphics driver may not offer it (Parallels and VMware Fusion are the likelier ones). The build itself does not need it.

### Linux, terminal first (not tested yet)
- Tested only as far as a sandbox could take it: the setup script and the presets were run, the math code was compiled with GCC 13 and Clang, but the full vcpkg build was not possible there.
- You need CMake 3.25 or newer (Ubuntu 22.04's apt cmake is older: use `pip install cmake` or `snap install cmake --classic`), Ninja, git, curl, zip, unzip, tar, pkg-config and GCC 11+ or Clang 14+.
- glfw needs the X11 and Wayland development packages. Debian and Ubuntu:
  `sudo apt install build-essential cmake ninja-build git curl zip unzip tar pkg-config libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libxext-dev libgl-dev libxkbcommon-dev libwayland-dev wayland-protocols extra-cmake-modules autoconf autoconf-archive automake libtool`
  `scripts/unix/setup.sh` checks all of this and prints the Debian, Fedora and Arch package lines when something is missing. It also clones vcpkg to `~/vcpkg`; add the `export VCPKG_ROOT=...` line it prints to your shell profile.
- Build and run: `scripts/unix/run.sh`, or `cmake --preset linux-ninja && cmake --build --preset linux-ninja-debug` and then `build/linux-ninja/bin/Debug/ember-demo`. The demo opens a window, so it needs a desktop session (X11 or Wayland) with working OpenGL 4.1 (Mesa is enough).
- No IDE is required. CLion, VS Code (CMake Tools extension) and others open `CMakePresets.json` as it is and offer the `linux-ninja` presets. If the IDE does not see `VCPKG_ROOT`, copy `CMakeUserPresets.json.example` to `CMakeUserPresets.json` and use the `linux-ninja-local` preset.
- Works on a Steam Machine (SteamOS is Arch based; install the Arch packages in a distrobox or after unlocking the root file system).

## OpenGL Context
Currently, an OpenGL 4.1 Core Context is used, for instructions on how to setup ember to be used with a different OpenGL profile, [see](.ai/rules/opengl-loader.md)

## Uses
glfw, OpenGL (glad), loguru, Tracy, EASTL, `std::filesystem`, sol2 and Lua, with vcpkg for packages. Versions, sources and the rules for adding one are in [`.ai/rules/dependencies.md`](.ai/rules/dependencies.md). Agents: start at [`AGENTS.md`](AGENTS.md).
