# Build and test

Only document or run what exists. Mark anything not yet verified or not present as **upcoming** or **untested**.

## Build (CMake + vcpkg)
One build system: CMake, with dependencies from vcpkg in manifest mode. It replaced premake5 and the Lua build scripts.

Tools: `cmake` (3.25 or newer), a generator (`ninja`, Xcode or Visual Studio 2022), `pkgconf` on macOS (a vcpkg host tool), and a vcpkg checkout (a full clone, not shallow) with `VCPKG_ROOT` pointing at it. The presets read `VCPKG_ROOT`, and vcpkg installs the packages in `vcpkg.json` during `cmake --preset`.

```bash
export VCPKG_ROOT=~/vcpkg      # a full clone of https://github.com/microsoft/vcpkg
git submodule update --init    # string_id, Remotery (and flextGL, only for regenerating the loader)
cmake --preset macos-ninja
cmake --build --preset macos-ninja-debug
```

| Preset | Platform | Generator | Status |
|---|---|---|---|
| `macos-ninja` | macOS, CLion | Ninja Multi-Config | built and run by the maintainer |
| `macos-xcode` | macOS, Xcode | Xcode | built (`BUILD SUCCEEDED`) |
| `windows-vs` | Windows | Visual Studio 17 2022 | **untested** |
| `linux-ninja` | Linux (Steam Machine, CLion) | Ninja Multi-Config | **untested** |

Build presets are named `<preset>-debug` (and `-release` for the Ninja ones). Output goes to `build/<preset>/` (`bin/<Config>/ember-test`, `lib/<Config>/`). `build/` is ignored. `CMAKE_EXPORT_COMPILE_COMMANDS` is on, so clangd and VS Code work.

### Helper scripts
Thin wrappers around the commands above, in `scripts/unix/` (`.sh`, for macOS and Linux) and `scripts/windows/` (`.bat`). Each starts from the repo root wherever it is run, and stops with a clear message on failure.

| Script | What it does |
|---|---|
| `setup` | Checks `git`, `cmake`, `ninja` (and `pkg-config` on macOS), clones and bootstraps vcpkg to `~/vcpkg` if missing, runs `git submodule update --init`, and prints the `VCPKG_ROOT` line to add to your shell profile |
| `configure [preset]` | `cmake --preset` (default `macos-ninja`, `linux-ninja` or `windows-vs` by OS) |
| `build [preset] [debug\|release]` | Configures if needed, then builds (default Debug) |
| `run [preset] [debug\|release]` | Builds, then launches `ember-test` from the build folder |
| `xcode` | macOS only (`scripts/unix/xcode.sh`): configures `macos-xcode` and opens the project |
| `clean [--vcpkg-cache]` | Deletes only `build/`. With the flag it also offers to delete vcpkg's binary cache, after a y/N prompt |
| `format` | `clang-format -i` on changed and new `.h/.hpp/.c/.cpp` files, skipping `src/thirdparty/`, `src/flextGL/` and `build/` |

Example: `scripts/unix/run.sh` or `scripts\windows\run.bat`. The `.sh` scripts are tested on macOS only (Ninja preset; `xcode.sh` and the `--vcpkg-cache` prompt were not exercised, and `format.sh` was only checked to fail cleanly without `clang-format`). **The `.bat` scripts and all Linux use are untested.**

### Layout
- `CMakeLists.txt` (top level), `CMakePresets.json`, `vcpkg.json` (pinned `builtin-baseline`, Lua follows the vcpkg baseline, currently 5.5.1; pin an older one with an `overrides` entry).
- `cmake/EmberModule.cmake`: the `ember_sources( <folder> files... )` helper. `cmake/ThirdParty.cmake`: flextGL, string_id and Remotery targets.
- `src/CMakeLists.txt` defines the single static library `ember` (C++20) and its links and platform defines (`TARGET_OS_MAC`, `_WINDOWS`). Each of `src/app`, `core`, `events`, `file`, `input`, `math`, `scripting` has a small `CMakeLists.txt` that lists its `.cpp` files. `src/ember-test/` builds the `ember-test` demo.
- **Add a source file:** add its name to that folder's `CMakeLists.txt` and re-run `cmake --preset`. Headers need nothing. Lists are explicit, not globbed.
- It is one library because `core` and `app` include each other. Splitting it into several libraries is **upcoming** and needs that cycle removed first.

### Warnings
`cmake/Warnings.cmake` defines `ember_enable_warnings( <target> )`, applied to `ember` and `ember-test` only (never third-party code). Clang/GCC get `-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion -Wold-style-cast -Wnon-virtual-dtor -Woverloaded-virtual -Wcast-align -Wnull-dereference -Wdouble-promotion -Wformat=2 -Wimplicit-fallthrough`; MSVC gets `/W4`. Pass `-DEMBER_WARNINGS_AS_ERRORS=ON` to fail on any warning (off by default). Only Clang on macOS has been checked, in Debug and Release. New code should build without warnings; use `static_cast`, `[[maybe_unused]]` or a commented-out parameter name rather than silencing a flag.

### Agent notes
- Check tools with `which` (`cmake`, `ninja`, `clang-format`) before running them, and report what you could not verify instead of guessing.
- A build writes a lot of files under `build/` and `~/vcpkg`. Don't run it unless asked or clearly needed to verify your change.
- Never claim the Windows or Linux presets work until a person has run them.

## Tests
There is no automated test suite today. `src/ember-test/main.cpp` is a manual demo that opens a window. Don't claim tests pass. **Upcoming:** a real unit test setup (UnitTest++ is on the TODO list of libs to research).

## Formatting
`.editorconfig` (tabs, LF, trimmed whitespace) and `.clang-format` (Allman, tabs, padded parentheses, right-aligned pointers) define the style. CLion reads both. `clang-format` may not be installed, so check with `which clang-format`. Format only the files you change (`clang-format -i <file>`) and don't reformat the repo or `src/thirdparty/`. `.clang-format` has not been validated against the existing code, so review the diff of any formatted file. **Never format anything under `src/thirdparty/`.** It is guarded by `src/thirdparty/.clang-format` (`DisableFormat: true`), `.clang-format-ignore`, and `.editorconfig` (settings unset there), but an editor "reformat" command can still bypass these. See `code-style.md`.
