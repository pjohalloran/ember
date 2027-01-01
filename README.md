# ember

A hobby desktop C++20 game engine with GLFW, OpenGL 4.1 core and a small math/system layer. See the [roadmap](.ai/rules/roadmap.md) for implemented and planned features.

## Build

Dependencies use CMake/vcpkg. Install Git, CMake 3.25+, a C++20 compiler and the platform tools below.

| Platform | Tools | Configure preset |
|---|---|---|
| macOS | Xcode; `brew install cmake ninja pkgconf` | `macos-ninja` or `macos-xcode` |
| Windows | Visual Studio 2022 with Desktop development with C++, C++ CMake tools and English language pack | `windows-vs` |
| Linux | GCC 11+ or Clang 14+, Ninja, pkg-config and GLFW/X11/Wayland/OpenGL development packages | `linux-ninja` |

Clone the repository, then run `scripts/unix/setup.sh` (macOS/Linux) or `scripts\windows\setup.bat`. These check prerequisites, clone/bootstrap a full vcpkg checkout if missing and print the `VCPKG_ROOT` setting to persist. Windows needs a full clone rather than Visual Studio's bundled vcpkg. Linux package guidance is in the setup script; Ubuntu 22.04's default CMake is too old.

Example on macOS, with vcpkg at its default location:

```sh
git clone git@github.com:pjohalloran/ember.git
cd ember
scripts/unix/setup.sh
export VCPKG_ROOT="$HOME/vcpkg"
cmake --preset macos-ninja
cmake --build --preset macos-ninja-debug
ctest --preset macos-ninja-debug
build/macos-ninja/bin/Debug/ember-demo
```

Substitute `linux-ninja` or `windows-vs` on those platforms; the Windows executable ends in `.exe`. Build/test presets append `-debug` or `-release` (Xcode has only Debug). Helpers `scripts/unix/run.sh` and `scripts\windows\run.bat` build and launch the demo.

The demo requires a desktop session and an OpenGL 4.1 driver. Recorded Windows x64/Linux CI builds and tests passed; interactive demos there and Windows ARM64 remain **untested**. Full commands, script options and verification history: [build guide](.ai/rules/build-and-test.md).

## IDEs

- **CLion:** open the repository and enable the host's Ninja preset. Make `VCPKG_ROOT` visible before starting the IDE; [troubleshooting](.ai/rules/build-and-test.md#opening-in-clion) covers environment settings and the untested default-profile fallback.
- **Xcode:** configure `macos-xcode`, then open `build/macos-xcode/ember.xcodeproj`.
- **Visual Studio:** use Open Folder with `windows-vs`, or `scripts\windows\vs.bat`; select `ember-demo` as startup target.

For machine-specific vcpkg paths, use `CMakeUserPresets.json.example`. Optional local platform debugging: [VM guide](docs/vm-setup.md).

## Profiling

The optional native Tracy viewer must match the [client version](.ai/rules/dependencies.md). Installation options (**untested**): `brew install tracy` on macOS, a matching [release](https://github.com/wolfpld/tracy/releases) on Windows, a distro package/source build on Linux, or `vcpkg install tracy[gui-tools]`. See [profiling details](.ai/rules/build-and-test.md#profiling).

## Project guides

- [Dependencies and versions](.ai/rules/dependencies.md)
- [Changing the OpenGL loader/profile](.ai/rules/opengl-loader.md)
- [Agent instructions](AGENTS.md)
