# Build and test

Only document or run what exists. Mark anything not yet verified or not present as **upcoming** or **untested**.

## Build (CMake + vcpkg)
One build system: CMake, with dependencies from vcpkg in manifest mode.

Tools: `cmake` (3.25 or newer), a generator (`ninja`, Xcode or Visual Studio 2022), `pkgconf` on macOS (a vcpkg host tool), and a vcpkg checkout (a full clone, not shallow) with `VCPKG_ROOT` pointing at it. The presets read `VCPKG_ROOT`, and vcpkg installs the packages in `vcpkg.json` during `cmake --preset`.

```bash
export VCPKG_ROOT=~/vcpkg      # a full clone of https://github.com/microsoft/vcpkg
cmake --preset macos-ninja
cmake --build --preset macos-ninja-debug
```

| Preset | Platform | Generator | Status |
|---|---|---|---|
| `macos-ninja` | macOS, CLion | Ninja Multi-Config | built and run by the maintainer |
| `macos-xcode` | macOS, Xcode | Xcode | built (`BUILD SUCCEEDED`) |
| `windows-vs` | Windows | Visual Studio 17 2022 | **untested** |
| `linux-ninja` | Linux (Steam Machine, CLion) | Ninja Multi-Config | **untested** |
| `<platform>-strict`, `<platform>-lean` | For `macos-ninja`, `linux-ninja` and `windows-vs` | as the base preset | Only the `macos-ninja` ones were built. `strict` makes warnings errors; `lean` turns the profiler and math `ToString()` off. See `defines.md` |

Build presets are named `<preset>-debug` (and `-release` for the Ninja ones). Output goes to `build/<preset>/` (`bin/<Config>/ember-test`, `lib/<Config>/`). `build/` is ignored. `CMAKE_EXPORT_COMPILE_COMMANDS` is on, so clangd and VS Code work.

### Opening in CLion
CLion reads `CMakePresets.json` and makes one profile per preset (Settings > Build, Execution, Deployment > CMake). Enable `macos-ninja` (or `linux-ninja`).
- CLion started from the Dock or Spotlight does **not** see `VCPKG_ROOT` from your shell profile, so the configure step fails to find vcpkg. Fix it one of two ways:
  - Copy `CMakeUserPresets.json.example` to `CMakeUserPresets.json` (gitignored), set your vcpkg path, and enable the `macos-ninja-local` profile. Recommended.
  - Or start CLion from a terminal where `VCPKG_ROOT` is set, or put `VCPKG_ROOT=<path>` in the profile's Environment field.
- The first configure installs the vcpkg packages, so it takes a while. Check the CMake tool window for errors.
- `.idea/` and CLion's default `cmake-build-*` folders are ignored; builds from presets go to `build/<preset>/`.
- `.clang-tidy` (small bug-finding set, own sources only) is picked up by CLion automatically. Command line: `clang-tidy -p build/macos-ninja <file>`. It has **not been run yet**, so expect to tune noisy checks.
- Not yet verified from a clean clone.

### Helper scripts
Thin wrappers around the commands above, in `scripts/unix/` (`.sh`, for macOS and Linux) and `scripts/windows/` (`.bat`). Each starts from the repo root wherever it is run, and stops with a clear message on failure.

| Script | What it does |
|---|---|
| `setup` | Checks `git`, `cmake`, `ninja` (and `pkg-config` on macOS), clones and bootstraps vcpkg to `~/vcpkg` if missing and prints the `VCPKG_ROOT` line to add to your shell profile |
| `configure [preset]` | `cmake --preset` (default `macos-ninja`, `linux-ninja` or `windows-vs` by OS) |
| `build [preset] [debug\|release]` | Configures if needed, then builds (default Debug) |
| `run [preset] [debug\|release]` | Builds, then launches `ember-test` from the build folder |
| `xcode` | macOS only (`scripts/unix/xcode.sh`): configures `macos-xcode` and opens the project |
| `clean [--vcpkg-cache]` | Deletes only `build/`. With the flag it also offers to delete vcpkg's binary cache, after a y/N prompt |
| `format` | `clang-format -i` on changed and new `.h/.hpp/.c/.cpp` files, skipping `build/` |

Example: `scripts/unix/run.sh` or `scripts\windows\run.bat`. The `.sh` scripts are tested on macOS only (Ninja preset; `xcode.sh` and the `--vcpkg-cache` prompt were not exercised, and `format.sh` was only checked to fail cleanly without `clang-format`). **The `.bat` scripts and all Linux use are untested.**

### Layout
- `CMakeLists.txt` (top level), `CMakePresets.json`, `vcpkg.json` (pinned `builtin-baseline`, Lua follows the vcpkg baseline, currently 5.5.1; pin an older one with an `overrides` entry).
- `cmake/EmberModule.cmake`: the `ember_sources( <folder> files... )` helper. Tracy comes from vcpkg (`find_package( Tracy )`) and is linked only with `EMBER_ENABLE_PROFILER` on.
- `src/CMakeLists.txt` defines the single static library `ember` (C++20) and its links and platform defines (`TARGET_OS_MAC`, `_WINDOWS`). Each of `src/app`, `core`, `events`, `file`, `input`, `math`, `scripting` has a small `CMakeLists.txt` that lists its `.cpp` files. `src/ember-test/` builds the `ember-test` demo.
- **Add a source file:** add its name to that folder's `CMakeLists.txt` and re-run `cmake --preset`. Headers need nothing. Lists are explicit, not globbed.
- It is one library because `core` and `app` include each other. Splitting it into several libraries is **upcoming** and needs that cycle removed first.

### Warnings
`cmake/Warnings.cmake` defines `ember_enable_warnings( <target> )`, applied to `ember` and `ember-test` only (never third-party code). Clang/GCC get `-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion -Wold-style-cast -Wnon-virtual-dtor -Woverloaded-virtual -Wcast-align -Wnull-dereference -Wdouble-promotion -Wformat=2 -Wimplicit-fallthrough`; MSVC gets `/W4`. Pass `-DEMBER_WARNINGS_AS_ERRORS=ON` to fail on any warning (off by default). Only Clang on macOS has been checked, in Debug and Release. New code should build without warnings; use `static_cast`, `[[maybe_unused]]` or a commented-out parameter name rather than silencing a flag.

### Agent notes
- Check tools with `which` (`cmake`, `ninja`, `clang-format`) before running them, and report what you could not verify instead of guessing.
- A build writes a lot of files under `build/` and `~/vcpkg`. Don't run it unless asked or clearly needed to verify your change.
- Never claim the Windows or Linux presets work until a person has run them.

### Profiling
With `EMBER_ENABLE_PROFILER` on (the default) ember links the Tracy client (vcpkg `tracy`, 0.15.0 at the current baseline) and the app listens for a viewer. Tracy's viewer is a native desktop app, not a browser page, and its version must match the client's. Ways to get it (**none tested here**):
- macOS: `brew install tracy` (the formula is 0.15.0; I did not check what it installs).
- Windows: the release zip from https://github.com/wolfpld/tracy/releases (pick the one matching the client version).
- Linux: a distro package, or build it from source.
- Any OS: `vcpkg install tracy[gui-tools]` builds the viewer from the vcpkg port.
Start `ember-test`, then connect the viewer to it. CPU zones, frame marks and the viewer itself were **not run** here (the demo needs a display). OpenGL GPU zones are off on macOS (Tracy disables them there because Apple's OpenGL timestamps are unreliable); on Windows and Linux they are compiled in but **untested**.

## Tests
There is no automated test suite today. `src/ember-test/main.cpp` is a manual demo that opens a window. Don't claim tests pass. **Upcoming:** a real unit test setup (UnitTest++ is on the TODO list of libs to research).

## Formatting
See `code-style.md` (style, `.clang-format`, `.editorconfig`) and the `style-changes` skill.
