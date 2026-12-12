# Build system and dependency evaluation (proposal, nothing here is built yet)

> Historical: written before the CMake + vcpkg migration. Its C++14, Lua 5.1 and premake statements describe the old state. Current facts are in `.ai/rules/`.

Written 2026-12-12. Versions were read from GitHub and the vcpkg `ports/` tree on that date. Nothing was built or timed: the machine had no `cmake`, `premake5`, `ninja` or `clang-format`. Everything marked *(upcoming)* is a plan.

## 1. Earlier review branches

| Branch | Verdict | What was done |
|---|---|---|
| `claude/review-gameframework-successor-vlkpt` (Premake error handling) | Good, small, correct in intent. Moot if Premake is dropped. | Applied as unstaged edits to `projects/`. One change from the original: `os.execute` success is accepted as `0` or `true`, because Lua 5.3 returns `true` and I could not verify what the Premake build returns (premake5 is not installed here). The original `~= 0` check could abort every build. |
| `claude/cmake-package-manager-poc-vlkpt` (CMake + Conan) | Right idea, not worth porting as is. | Not ported. See below. |

Why the PoC was not ported:
- It is Conan based, and the maintainer doubts Conan. It also pins versions that are not the ones in this repo (`string_id` v1.1.0, `lua` 5.4.7), so it would build different code than today.
- `CMAKE_COMPARISON.md` states "10-20 min vs 2-3 min" build times. These were estimates and were never measured. Do not quote them.
- It lists `app core events file input scripting` sources but not `math/` or the moved `FileSystem` folder, and uses per-folder private include dirs although code includes paths rooted at `src/` (`#include "core/Ember.h"`).
- It adds a `CMakeLists.txt`, which `build-and-test.md` says not to do until asked.
- Worth reusing later: the platform link lists (Cocoa, IOKit, CoreVideo, OpenGL on macOS; opengl32 on Windows; GL, dl, pthread on Linux), Remotery's Metal `.mm` on Apple, `CMAKE_EXPORT_COMPILE_COMMANDS`, and the `TARGET_OS_MAC` / `_WINDOWS` defines. The proposed layout below carries these over. Both branches stay on the remote for reference.

## 2. Dependencies

| Library | Pinned here | Latest (2026-12-12) | Maintained? | Linux / macOS / Windows | CMake | Recommendation |
|---|---|---|---|---|---|---|
| glfw | 3.2.1 (2016) | 3.5.1 (Jul 2026) | Yes, active | All three (X11 and Wayland on Linux) | Native, in vcpkg | **Keep, upgrade to 3.5.1.** Best choice for a hobby engine. |
| EASTL | 3.05.07 | 3.27.01 (Nov 2025) | Slowly | All three | Native, in vcpkg (3.27.1) | **Keep for now, upgrade.** It matches the data-oriented goal and the project rules. It needs the `operator new[]` hooks already in `ember_eastl_memory.cpp`. Revisit only if it becomes a build burden: `std::` containers are fine for a hobby engine. |
| loguru | 1.5.0 | 2.2.0 (Sep 2026) | Yes, again | All three | Works, in vcpkg (2.1.0) | **Keep, upgrade.** Single header, matches the `LOG_F`/`DCHECK_*` use. spdlog is the mainstream alternative (1.17.0, active) but needs fmt and a rewrite of every log and check macro for little gain. |
| Remotery | v1.0.0~171 | v1.2.1 (2022), commits to Aug 2024 | Barely | Works, Metal on macOS | Plain C files, easy to add | **Replace with Tracy** (0.15.0, very active, GL, CMake, in vcpkg) when profiling matters. Tracy is the de facto standard now and the viewer is far better. Remotery is fine until then. |
| filesystem (wjakob) | 0a539a6 | wjakob's repo is old; the live fork is `gulrak/filesystem` 1.5.16 | wjakob: no | n/a | n/a | **Remove.** Use `std::filesystem`. It is C++17, but the project is C++14. Either move to C++17 (every current Xcode, MSVC and GCC 8+ supports it) or use `ghc::filesystem` (gulrak, C++11, header-only, active, in vcpkg) as a drop-in. Recommendation: move the project to C++17.  |
| string_id (foonathan) | v2.0-2 | v2.0-3 (2019), last push 2020 | Dormant, but small and stable | All three | Has CMake, not in vcpkg | **Keep, but consider replacing.** It is only used for `StringHash`. A 64-bit constexpr FNV-1a hash in `core/` (about 20 lines, C++14 constexpr) removes a dependency and a build step. It is behind the `StringHash` abstraction already, so the swap is local. |
| sol2 | v2.18.4 + 3 | 3.5.0 (v4.0.0-alpha exists) | Moderate, slow commits | All three, header-only | Native, in vcpkg | **Keep, upgrade to 3.5.0.** It is a major version jump (v2 to v3), so `ScriptingSystem` needs a compile check. **sol2 3.x requires C++17** (its README says so), which is another reason to move the project to C++17. Staying on C++14 means staying on sol2 2.x. |
| lua | 5.1.5 | 5.5.1 | Yes | All three | Easy, in vcpkg | **Decision needed.** sol2 3.5.0 says it supports Lua 5.1+ and LuaJIT; Lua 5.5 support is unverified. Safest is Lua 5.4, which is the standard and works everywhere. |
| LuaJIT | 2.0.3 | rolling (no releases, pushed 2026-11-28; vcpkg 2026-11-19) | Active on rolling branches | x64 fine, ARM64 Mac OK on current branches | Own makefile, not CMake native | **Drop for now.** Lua 5.4 is simpler and portable. LuaJIT is Lua 5.1 only, so scripts would fork. Revisit if scripting speed is measured as a problem. |
| flextGL | checked-in output, GL 4.1 | upstream repo has moved (redirects), little activity | Low | Generated loader works anywhere | A plain `.c` file | **Replace with glad2 later (optional).** glad 2.0.8 is active, generates from the official registry, and is in vcpkg. flextGL works today and the output is checked in, so this is low priority. Note macOS caps at GL 4.1, which is fine. |

Two things to know about Linux and the Steam Machine: SteamOS is Arch based, so GL via Mesa and glfw with X11 or Wayland work. `core/EmberPlatform.h` and `check_platform_supported()` currently reject Linux, so a small amount of platform code is needed (`__linux__` define, no Cocoa). GL 4.1 core is available on Mesa.

## 3. Package management

C++ dependency management has genuinely improved since ~2016. Today there are credible package managers, and CMake itself fetches dependencies.

| Option | Pros | Cons | Fit for ember |
|---|---|---|---|
| vcpkg (manifest mode) | One `vcpkg.json`, pinned with a `builtin-baseline` commit, works with CLion, VS and Xcode via CMake toolchain file, one command to bootstrap, huge catalogue (everything in section 2 except Remotery and string_id) | Source builds on first run, slow the first time; needs a vcpkg checkout; fewer binary caches for hobby use | **Best fit.** Matches "minimal config" and the three platforms. |
| Conan 2 | Powerful, binary packages, good CMake integration | Python tool, profiles, `conanfile`, more concepts to learn, the maintainer already doubts it | Overkill here. |
| CMake `FetchContent` | No extra tool, pinned by git tag or hash, built with the project | Re-downloads per build dir, no binary reuse, each dependency's own CMake runs in your build | Good for a few small libs. |
| CPM.cmake | A thin wrapper over `FetchContent` with caching (`CPM_SOURCE_CACHE`) and one-line `CPMAddPackage` | Still builds everything from source | **Good second choice, and the simplest to read.** |
| Pinned git submodules + `add_subdirectory` | Nothing new to learn, exactly the current model, versions are commits | Manual updates, must init submodules, only libraries with good CMake | Works, but you already feel the pain of old pins. |

**Recommendation:** vcpkg manifest mode for the packaged libraries (glfw, EASTL, loguru, sol2, lua, later Tracy), and keep small or custom things in the repo (flextGL output, and Remotery as a submodule until it is replaced). If vcpkg feels heavy, CPM.cmake is the fallback and keeps everything inside CMake files.

## 4. Keeping CMake readable

CMake's syntax is awkward, but most of the pain comes from old-style global commands and one huge file. A readable layout:

- Modern, target-based CMake only (`target_*` commands, never global `include_directories` or `link_libraries`).
- One small `CMakeLists.txt` per module, about 10 lines each, with a comment saying what it is.
- Helper functions live in `cmake/EmberModule.cmake`, so each module is a single call.
- All settings are in `CMakePresets.json`, not in long command lines.
- Source lists are explicit or use a single `ember_glob()` helper, never copy-pasted globs.

```
CMakeLists.txt             top level: project, options, add_subdirectory
CMakePresets.json          presets: windows-vs, macos-xcode, macos-ninja, linux-ninja
vcpkg.json                 dependency list (manifest mode)
cmake/EmberModule.cmake    the helper function
src/core/CMakeLists.txt    one per module (app, events, file, input, math, scripting, ember-test)
```

`cmake/EmberModule.cmake`:

```cmake
# ember_module(<name> [DEPENDS <libs>...])
# Builds every .cpp in the current folder as a static library called ember_<name>.
# Headers are included as "<module>/File.h", rooted at src/, like the existing code.
function(ember_module name)
	cmake_parse_arguments(ARG "" "" "DEPENDS" ${ARGN})
	file(GLOB sources CONFIGURE_DEPENDS *.cpp)
	add_library(ember_${name} STATIC ${sources})
	target_include_directories(ember_${name} PUBLIC ${PROJECT_SOURCE_DIR}/src)
	target_link_libraries(ember_${name} PUBLIC ${ARG_DEPENDS})
	target_compile_features(ember_${name} PUBLIC cxx_std_14)
endfunction()
```

`src/scripting/CMakeLists.txt` (the whole file):

```cmake
# Lua scripting, built on sol2.
ember_module(scripting DEPENDS ember_core sol2 lua)
```

`CMakePresets.json` (shortened):

```json
{
  "version": 6,
  "configurePresets": [
    { "name": "base", "hidden": true,
      "cacheVariables": {
        "CMAKE_EXPORT_COMPILE_COMMANDS": "ON",
        "CMAKE_TOOLCHAIN_FILE": "$env{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake" } },
    { "name": "macos-ninja",  "inherits": "base", "generator": "Ninja",  "binaryDir": "build/macos-ninja" },
    { "name": "macos-xcode",  "inherits": "base", "generator": "Xcode",  "binaryDir": "build/macos-xcode" },
    { "name": "windows-vs",   "inherits": "base", "generator": "Visual Studio 17 2022", "binaryDir": "build/windows-vs" },
    { "name": "linux-ninja",  "inherits": "base", "generator": "Ninja",  "binaryDir": "build/linux-ninja" }
  ]
}
```

Per-module libraries rather than one big one keeps dependencies visible, which fits the "few classes, simple" goal. If that is too fine-grained, one `ember` library with a single glob is also acceptable. Ninja presets are what CLion uses on macOS and Linux; the Xcode and Visual Studio generators keep your current IDE workflows (Xcode on macOS, Visual Studio on Windows). Note Premake5 and the Lua scripts could then be deleted, which removes the Premake, Lua, CMake layering.

## 5. Decisions needed

1. **Package manager:** vcpkg manifest mode (recommended) or CPM.cmake.
2. **C++ standard:** stay on C++14 and use `ghc::filesystem`, or move to C++17 and use `std::filesystem` (recommended). This is a project-rule change (`code-style.md` says C++14 only).
3. **Lua:** Lua 5.4 only (recommended), dropping LuaJIT, or keep both.
4. **string_id:** keep, or replace with a small in-repo constexpr hash.
5. **Remotery:** keep until later, then Tracy (recommended), or switch now.
6. **Linux scope:** add a Linux target (needs `__linux__` handling in `EmberPlatform.h` and removing the Linux rejection) at the same time as CMake, or after.
7. **Go-ahead** to implement the CMake migration, which would also delete Premake. Not started.
