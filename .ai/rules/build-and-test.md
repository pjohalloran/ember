# Build and test

Only document or run what exists. Mark anything not yet verified or not present as **upcoming** or **untested**.

## Build (CMake + vcpkg)
One build system: CMake, with dependencies from vcpkg in manifest mode.

Tools: `cmake` (3.25 or newer), a generator (`ninja`, Xcode or Visual Studio 2022), a C++20 compiler (Apple Clang, MSVC from Visual Studio 2022, GCC 11+ or Clang 14+ on Linux), `pkgconf` on macOS and `pkg-config` on Linux (vcpkg host tools), on Linux also `curl zip unzip tar` and the glfw system packages (see Linux below), and a vcpkg checkout (a full clone, not shallow) with `VCPKG_ROOT` pointing at it. The presets read `VCPKG_ROOT`, and vcpkg installs the packages in `vcpkg.json` during `cmake --preset`.

```bash
export VCPKG_ROOT=~/vcpkg      # a full clone of https://github.com/microsoft/vcpkg
cmake --preset macos-ninja
cmake --build --preset macos-ninja-debug
```

| Preset | Platform | Generator | Status |
|---|---|---|---|
| `macos-ninja` | macOS, CLion | Ninja Multi-Config | built and run by the maintainer |
| `macos-xcode` | macOS, Xcode | Xcode | built (`BUILD SUCCEEDED`) |
| `windows-vs` | Windows | Visual Studio 17 2022 (host architecture: x64, or ARM64 on an ARM PC) | built and tested in CI (x64); **not run by hand** on a Windows machine |
| `linux-ninja` | Linux (terminal first; any IDE that reads presets) | Ninja Multi-Config | built and tested in CI (GCC); **not run by hand** on a Linux machine |
| `macos-ninja-sanitize`, `linux-ninja-sanitize` | macOS and Linux | as the base preset | AddressSanitizer and UndefinedBehaviorSanitizer on (`EMBER_SANITIZE`), Debug only (`<preset>-debug`). Passed on macOS (Apple Clang) and in CI on Linux (GCC) |
| `<platform>-strict`, `<platform>-lean` | For `macos-ninja`, `linux-ninja` and `windows-vs` | as the base preset | Only the `macos-ninja` ones were built. `strict` makes warnings errors; `lean` turns the profiler and math `ToString()` off. See `defines.md` |

Build presets are named `<preset>-debug` and `<preset>-release` (the Xcode one only has debug), also for the `-strict` and `-lean` variants, for example `linux-ninja-strict-debug`. Output goes to `build/<preset>/` (`bin/<Config>/ember-demo`, `lib/<Config>/`). `build/` is ignored. `CMAKE_EXPORT_COMPILE_COMMANDS` is on, so clangd and VS Code work.

### Opening in CLion
CLion reads `CMakePresets.json` and makes one profile per preset (Settings > Build, Execution, Deployment > CMake). Enable `macos-ninja` (or `linux-ninja`).
- CLion's default `Debug` profile ignores the presets. `CMakeLists.txt` then picks up the vcpkg toolchain from `VCPKG_ROOT`, or `~/vcpkg` when that is not set, and builds into `cmake-build-debug/`. A cache from a failed configure keeps no toolchain: use Tools > CMake > Reset Cache and Reload Project. **Not yet verified** in CLion.
- `Could not find toolchain file /scripts/buildsystems/vcpkg.cmake` means CLion does not see `VCPKG_ROOT`. On macOS, export it in `~/.zshrc` (see `README.md`), quit CLion completely, start it again and reload CMake. If it is still not seen:
  - Copy `CMakeUserPresets.json.example` to `CMakeUserPresets.json` (gitignored), set your vcpkg path, and enable the `macos-ninja-local` profile.
  - Or start CLion from a terminal where `VCPKG_ROOT` is set, or put `VCPKG_ROOT=<path>` in the profile's Environment field.
- The first configure installs the vcpkg packages, so it takes a while. Check the CMake tool window for errors.
- `.idea/` and CLion's default `cmake-build-*` folders are ignored; builds from presets go to `build/<preset>/`.
- `.clang-tidy` (small bug-finding set, own sources only) is picked up by CLion automatically. Command line: `clang-tidy -p build/macos-ninja <file>`. It has **not been run yet**, so expect to tune noisy checks.
- The `macos-ninja` profile with `VCPKG_ROOT` from `~/.zshrc` was verified by the maintainer on a clean checkout on macOS.

### Visual Studio (Windows) - untested
Needs Visual Studio 2022 with "Desktop development with C++" and "C++ CMake tools for Windows", plus the "English language pack" component (vcpkg checks for it).
- Open Folder: File > Open > Folder on the repository, then pick the `Windows (Visual Studio 2022)` configuration. Visual Studio reads `CMakePresets.json` and `CMakeUserPresets.json`.
- Solution: `scripts\windows\vs.bat` (or `cmake --preset windows-vs`) and open `build\windows-vs\ember.sln`; set `ember-demo` as the startup project.
- `VCPKG_ROOT` must be a user environment variable set before Visual Studio starts (`setx VCPKG_ROOT C:\Users\you\vcpkg`), or use `CMakeUserPresets.json` with the `windows-vs-local` preset. Visual Studio's bundled vcpkg is not a full git clone and does not work with ember's `builtin-baseline`.
- vcpkg's default Windows triplet is dynamic (`x64-windows`, or `arm64-windows` on ARM): glfw becomes a DLL that vcpkg copies next to `ember-demo.exe`. If the demo fails to start with a missing DLL, build through CMake (not by copying the exe) so that copy step runs.
- A Ninja preset for Windows (Open Folder with `cl.exe`) is **upcoming**, not added: it needs the architecture chosen per machine.

### Linux (terminal first) - mostly untested
- Packages for glfw (X11 and Wayland) and OpenGL, Debian and Ubuntu names: `libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libxext-dev libgl-dev libxkbcommon-dev libwayland-dev wayland-protocols extra-cmake-modules autoconf autoconf-archive automake libtool`; plus `build-essential ninja-build pkg-config curl zip unzip tar git`. `scripts/unix/setup.sh` checks them through `pkg-config` and prints Fedora and Arch equivalents. This list is the set that was installed when checking; the exact minimum for the glfw port was not determined.
- Ubuntu 22.04's `cmake` is 3.22: too old. `setup.sh` checks the version.
- Any IDE that reads CMake presets (CLion, VS Code with CMake Tools, Qt Creator) can open the repository and use `linux-ninja`. Use `CMakeUserPresets.json.example` for `VCPKG_ROOT` when the IDE does not inherit your shell.
- What was run (Ubuntu 24.04 x86_64 sandbox, CMake 3.28, GCC 13.3, Clang): `setup.sh`, listing every preset, and a syntax-only compile with the strict warning flags of the files that do not need EASTL or loguru (four of the eight `math/*.cpp` files (Frustum, Matrix4, Plane, Random) plus the math headers they pull in; the other four include EASTL). The vcpkg install was blocked there (downloads from github.com refused), so there was no full configure, link or run. Fixes found that way: `std::sqrt`/`std::sin`/... instead of the global ones (the global `sqrt( float )` is double only with libstdc++) and a `U32` cast in `Random::Value()` (`std::mt19937::result_type` is 64-bit on Linux).

### Helper scripts
Thin wrappers around the commands above, in `scripts/unix/` (`.sh`, for macOS and Linux) and `scripts/windows/` (`.bat`). Each starts from the repo root wherever it is run, and stops with a clear message on failure.

| Script | What it does |
|---|---|
| `setup` | Checks `git`, `cmake` (3.25+), `ninja` (and `pkg-config` on macOS; on Linux a compiler, `curl zip unzip tar` and the glfw packages; on Windows Visual Studio 2022 through `vswhere`), clones and bootstraps vcpkg to `~/vcpkg` if missing and prints the `VCPKG_ROOT` line to add to your shell profile |
| `configure [preset]` | `cmake --preset` (default `macos-ninja`, `linux-ninja` or `windows-vs` by OS) |
| `build [preset] [debug\|release]` | Configures if needed, then builds (default Debug) |
| `run [preset] [debug\|release]` | Builds, then launches `ember-demo` from the build folder |
| `xcode` | macOS only (`scripts/unix/xcode.sh`): configures `macos-xcode` and opens the project |
| `vs` | Windows only (`scripts\windows\vs.bat`): configures `windows-vs` and opens `ember.sln` |
| `clean [--vcpkg-cache]` | Deletes only `build/`. With the flag it also offers to delete vcpkg's binary cache, after a y/N prompt |
| `test [preset] [debug\|release] [ctest args]` | Builds, then runs the unit tests with `ctest` (extra arguments go to `ctest`, for example `-R Vector3`) |
| `format` | `clang-format -i` on changed and new `.h/.hpp/.c/.cpp` files, skipping `build/` |

Example: `scripts/unix/run.sh` or `scripts\windows\run.bat`. The `.sh` scripts are tested on macOS only (Ninja preset; `xcode.sh` and the `--vcpkg-cache` prompt were not exercised, and `format.sh` was only checked to fail cleanly without `clang-format`). **The `.bat` scripts and all Linux use are untested.**

### Layout
- `CMakeLists.txt` (top level), `CMakePresets.json`, `vcpkg.json` (pinned `builtin-baseline`, Lua follows the vcpkg baseline, currently 5.5.1; pin an older one with an `overrides` entry).
- `cmake/EmberModule.cmake`: the `ember_sources( <folder> files... )` helper. Tracy comes from vcpkg (`find_package( Tracy )`) and is linked only with `EMBER_ENABLE_PROFILER` on.
- `src/CMakeLists.txt` defines the single static library `ember` (C++20) and its links and platform defines (`TARGET_OS_MAC`, `_WINDOWS`). Each of `src/app`, `core`, `events`, `file`, `input`, `math`, `scripting` has a small `CMakeLists.txt` that lists its `.cpp` files. `src/ember-demo/` builds the `ember-demo` demo.
- `ember-tests` (see Tests) is defined in the top-level `CMakeLists.txt` when `EMBER_BUILD_TESTS` is on; each `src/<area>/CMakeLists.txt` adds its test files with `ember_tests()`.
- **Add a source file:** add its name to that folder's `CMakeLists.txt` and re-run `cmake --preset`. Headers need nothing. Lists are explicit, not globbed.
- It is one library because `core` and `app` include each other. Splitting it into several libraries is **upcoming** and needs that cycle removed first.

### Warnings
`cmake/Warnings.cmake` defines `ember_enable_warnings( <target> )`, applied to `ember` and `ember-demo` only (never third-party code). Clang/GCC get `-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion -Wold-style-cast -Wnon-virtual-dtor -Woverloaded-virtual -Wcast-align -Wnull-dereference -Wdouble-promotion -Wformat=2 -Wimplicit-fallthrough`; MSVC gets `/W4 /utf-8 /MP`. With `-DEMBER_WARNINGS_AS_ERRORS=ON` GCC keeps `-Wnull-dereference` as a warning (`-Wno-error=null-dereference`) because it reports false positives when optimising. Pass `-DEMBER_WARNINGS_AS_ERRORS=ON` to fail on any warning (off by default). Only Clang on macOS has been checked in full, in Debug and Release. On Linux the math code was compiled (syntax only) with GCC 13 and Clang and is clean; MSVC `/W4` has **not** been run, so expect some first-build warnings on Windows. New code should build without warnings; use `static_cast`, `[[maybe_unused]]` or a commented-out parameter name rather than silencing a flag.

### Agent notes
- Check tools with `which` (`cmake`, `ninja`, `clang-format`) before running them, and report what you could not verify instead of guessing.
- A build writes a lot of files under `build/` and `~/vcpkg`. After any code change, build and run the unit tests (see Tests) to verify it; for changes that touch no code (docs only), don't build.
- After code changes, run the `style-changes` then `run-unit-tests` skills (see `AGENTS.md`). New or changed behaviour needs a test in the same change.
- Never claim the Windows or Linux presets work until a person has run them.

### Profiling
With `EMBER_ENABLE_PROFILER` on (the default) ember links the Tracy client (vcpkg `tracy`, 0.15.0 at the current baseline) and the app listens for a viewer. Tracy's viewer is a native desktop app, not a browser page, and its version must match the client's. Ways to get it (**none tested here**):
- macOS: `brew install tracy` (the formula is 0.15.0; I did not check what it installs).
- Windows: the release zip from https://github.com/wolfpld/tracy/releases (pick the one matching the client version).
- Linux: a distro package, or build it from source.
- Any OS: `vcpkg install tracy[gui-tools]` builds the viewer from the vcpkg port.
Start `ember-demo`, then connect the viewer to it. CPU zones, frame marks and the viewer itself were **not run** here (the demo needs a display). OpenGL GPU zones are off on macOS (Tracy disables them there because Apple's OpenGL timestamps are unreliable); on Windows and Linux they are compiled in but **untested**.

## Tests
Unit tests use Catch2 v3 (vcpkg `catch2`, the `tests` feature of `vcpkg.json`) and CTest. They live next to the code they test, in `src/<area>/tests/` (for example `src/math/tests/Vector3Tests.cpp`), and build into one executable, `ember-tests`, and every Catch2 test case is registered with CTest as its own test (`catch_discover_tests`). `src/ember-demo/main.cpp` is still the manual demo that opens a window; it is not a test.
- Run all: `ctest --preset macos-ninja-debug` (the test presets match the build presets, output on failure is on), or `scripts/unix/test.sh` / `scripts\windows\test.bat`. One test or group: `ctest --preset <p> -R Vector3`, or run `build/<preset>/bin/<Config>/ember-tests "[math]"` (Catch2 tags; `--list-tests` lists them).
- CMake option `EMBER_BUILD_TESTS` (ON by default) builds them; turning it off skips Catch2 as well. The `lean` presets keep tests on, so tests must not call the math `ToString()` or the profiler.
- Add a test: put a `*Tests.cpp` in that area's `tests/` folder, list it in the area's `CMakeLists.txt` with `ember_tests( <area> tests/XTests.cpp )` (helper in `cmake/EmberModule.cmake`; the `ember-tests` target itself is defined in the top-level `CMakeLists.txt`) and re-run `cmake --preset`. Test code is never part of the `ember` library. Tests never open a window or a GL context.
- IDEs: CLion lists the tests from CTest and Catch2 (macOS verified only by running `ctest`, the CLion UI itself was **not** checked). Visual Studio Test Explorer reads CTest through the preset (**untested**). Xcode builds `ember-tests` as a normal target, but its Test navigator does not list Catch2 cases (run the target, or use `ctest`).
- CI (`.github/workflows/ci.yml`) runs `ctest` after the build in every job and uploads the JUnit XML. One extra Linux job ("Linux Sanitize") builds `linux-ninja-sanitize` and runs the tests under ASan and UBSan (a finding fails the test; leak detection is on by default on Linux, so a leak reported there may need a look). One more ("Linux Cramer") configures with `-DEMBER_MATRIX_USE_CRAMER_INVERSE=ON` so the optional `Matrix4` inverse runs through the same tests. Ran green in CI on Linux, Windows and macOS (as of the Frustrum commit); the sanitizer and Cramer jobs on Linux were green on their first run. The Visual Studio and CLion IDE runs themselves are not checked.

## Formatting
See `code-style.md` (style, `.clang-format`, `.editorconfig`) and the `style-changes` skill.
