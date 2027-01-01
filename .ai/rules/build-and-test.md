# Build and test

CMake is the only build system; dependencies use vcpkg manifest mode. Check tools with `which` before running them. Docs-only changes do not need a build. After C/C++ or CMake changes, finish with [style-changes](../skills/style-changes/SKILL.md), then [run-unit-tests](../skills/run-unit-tests/SKILL.md); new behavior needs regression tests.

## Requirements and presets

Use CMake 3.25+, a C++20 compiler, the preset's generator, and a full (not shallow) vcpkg checkout. Presets read `VCPKG_ROOT`; configure installs manifest packages. macOS also needs `pkgconf`; Linux needs `pkg-config` and GLFW development packages.

```sh
export VCPKG_ROOT="$HOME/vcpkg"
cmake --preset macos-ninja
cmake --build --preset macos-ninja-debug
ctest --preset macos-ninja-debug
```

| Configure preset | Generator |
|---|---|
| `macos-ninja`, `linux-ninja` | Ninja Multi-Config |
| `macos-xcode` | Xcode |
| `windows-vs` | Visual Studio 17 2022; host x64 or ARM64 |

Build/test presets append `-debug` or `-release`; Xcode and sanitizer presets have only Debug. `-strict`/`-lean` variants exist for the Ninja presets and `windows-vs`; sanitizer variants exist for macOS/Linux Ninja. Their options live in [defines.md](defines.md).

Output: `build/<preset>/bin/<Config>/` and `lib/<Config>/`. Compile commands are exported. `build/`, `.idea/` and `cmake-build-*` are ignored.

## Opening in CLion

Enable `macos-ninja` or `linux-ninja` under Settings > Build, Execution, Deployment > CMake. The macOS preset workflow was verified with `VCPKG_ROOT` from `~/.zshrc`.

- `/scripts/buildsystems/vcpkg.cmake` not found: the IDE cannot see `VCPKG_ROOT`. Set it in the profile environment, launch CLion from a configured shell, or restart CLion after exporting it. Alternatively use the appropriate `-local` preset from `CMakeUserPresets.json.example` with a machine-specific path.
- Without a preset, root CMake attempts `VCPKG_ROOT`, then `~/vcpkg` (`%USERPROFILE%/vcpkg` on Windows), unless the caller supplied a toolchain. The default Debug profile uses `cmake-build-debug/`; this fallback is **untested in CLion**. Reset Cache and Reload Project after a failed configure retained a bad cache.
- `.clang-tidy` supplies a small bug-finding set. CLI form: `clang-tidy -p build/macos-ninja <file>`; a full command-line tidy pass has not been verified.

## Windows and Linux

Windows needs Visual Studio 2022 with Desktop development with C++, C++ CMake tools and the English language pack. Use Open Folder with `windows-vs`, or `scripts\windows\vs.bat` and `build\windows-vs\ember.sln`; choose `ember-demo` as startup target. Set `VCPKG_ROOT` before starting the IDE, or use `windows-vs-local`. The bundled vcpkg is not a suitable full clone.

The default Windows vcpkg triplets are dynamic: CMake copies DLLs beside the executable. Build through CMake if a copied executable cannot find glfw. ARM64 is offered by the generator but **untested**; recorded CI was x64.

Linux needs GCC 11+ or Clang 14+, Ninja and X11/Wayland/OpenGL development packages. Exact package checks and Debian/Fedora/Arch guidance are in [setup.sh](../../scripts/unix/setup.sh); the [CI workflow](../../.github/workflows/ci.yml) records Ubuntu packages. The exact minimum package set is undetermined. Ubuntu 22.04's default CMake is too old. The demo needs a desktop session and working OpenGL 4.1.

## Helper scripts

Scripts run from the repo root and stop on failure. Unix defaults to the host's Ninja preset; Windows uses `windows-vs`. Extensions/locations are `scripts/unix/*.sh` and `scripts/windows/*.bat`.

| Script | Behavior |
|---|---|
| `setup` | Check tools/system packages; clone/bootstrap missing vcpkg in the user's home; print environment setup |
| `configure [preset]` | Configure |
| `build [preset] [debug\|release]` | Configure if needed, then build (default Debug) |
| `run [preset] [debug\|release]` | Build and launch the demo |
| `test [preset] [debug\|release] [ctest args]` | Build and test; accepts filters such as `-R Vector3` |
| `xcode` / `vs` | Configure/open the corresponding IDE project |
| `clean [--vcpkg-cache]` | Delete `build/`; optionally offer binary-cache deletion after a y/N prompt |
| `format` | Format changed/new C/C++ files; skips `build/` |

## Sources and warnings

Root CMake defines `ember-tests`; `src/CMakeLists.txt` defines `ember` and platform links. Areas register explicit `.cpp` lists with `ember_sources()` and tests with `ember_tests()` from `cmake/EmberModule.cmake`. After adding/removing/moving sources, update the area's list and reconfigure. Headers need no registration.

`cmake/Warnings.cmake` applies warnings to `ember`, `ember-demo` and `ember-tests`, never dependencies. New code must be warning-clean: use casts or unused-parameter markers rather than suppressing flags. `EMBER_WARNINGS_AS_ERRORS` defaults off; GCC's null-dereference warning remains nonfatal even in strict mode because of optimization false positives. Exact flags live in that CMake file.

## Tests

Catch2 v3 tests live in `src/<area>/tests/`, link only to `ember-tests`, and register individually with CTest. They never open a window or GL context; `ember-demo` is manual.

- Add a `*Tests.cpp` through the area's `ember_tests()` list, then reconfigure.
- Test presets match build presets and show failures. Filter with `ctest --preset macos-ninja-debug -R Vector3`, or Catch2 tags: `build/macos-ninja/bin/Debug/ember-tests "[math]"` (`--list-tests` lists cases).
- `EMBER_BUILD_TESTS=OFF` skips Catch2. Lean still builds tests, so tests must not depend on math `ToString()` or profiling.
- Explicit time/Random overloads let Event, timers and random helpers run without a global app.
- CLion/Visual Studio test UIs are **untested**. Xcode builds the executable; run it or CTest rather than expecting entries in its Test navigator.

## Profiling

Use a native Tracy viewer matching the client version in [dependencies.md](dependencies.md). README lists installation options; viewer installation and live CPU/GPU capture are **untested**. The app listens for the viewer when profiling is enabled. GPU zones are disabled on macOS and untested on Windows/Linux. API rules live in the dependency guide.

## Verification

Recorded results, not a claim about the latest push:

- macOS Ninja demo built/run by the maintainer; Xcode built. After the math and allocation fixes, local Debug, Release and ASan/UBSan tests passed 99/99 each; the sanitizer run explicitly enabled `alloc_dealloc_mismatch=1`.
- Windows x64 and Linux GCC built/tested in CI; interactive demos have **not been run by hand** there.
- Inspected CI run [53148259135](https://github.com/pjohalloran/ember/actions/runs/53148259135) at `76c0a7f` (2027-01-01): Windows Debug/Release failed on the `small` macro collision; Linux Sanitize failed three input tests on an EASTL malloc/delete[] mismatch. The other five jobs passed. Local fixes still require Windows/Linux CI verification.
- The renamed variant test buffer also passed a local syntax check with Windows' `small` macro defined; this is not an MSVC build.
- macOS/Linux ASan+UBSan presets previously passed locally/in CI respectively. Linux CI also exercises the optional Cramer inverse. CI uploads JUnit XML; see [ci.yml](../../.github/workflows/ci.yml).
- Strict/lean builds were verified only on macOS. Broader GCC/MSVC warning cleanliness is **untested**.
- Unix helper scripts were exercised on macOS Ninja; Xcode opening, cache-deletion prompts, Windows scripts and manual Linux script use remain **untested**. The CLI format script was only checked to fail cleanly without clang-format.
