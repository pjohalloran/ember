# Roadmap and status

Living list of what is done and what is open. Migrated from the former `notes/TODO.md` and `notes/DONE.md` (the `notes/` folder no longer exists). Agents: read this before large work. When you finish or add an item, update it in the same change. Items marked *(upcoming)* are not built yet, so never describe them as existing.

## Goals
- Desktop only. Run equally well on macOS and Windows.
- Simplicity.
- Performance, with data-oriented design as priority 1.
- Minimal, useful third-party libs. The original goal said to install them with the conan package manager; conan is **not** used today (libs come from vcpkg, with a few git submodules), so treat that as a dropped or upcoming goal until the build migration decides.
- Third-party header-only libs preferred, static libs at a stretch, no dynamic libs (except OpenGL).
- Third-party libs hidden behind abstractions, called directly only when they are understandable.
- C/C++ with no exceptions, no deep object hierarchies in critical parts, minimal classes.

## Done
- Research premake5; initial premake configs; code styling script (since replaced by `.clang-format`/`.editorconfig`, see `build-and-test.md`).
- Simple demo that opens a window and a GL context:
  - clone and script the install of the initial third-party dependencies;
  - premake scripts that generate Xcode and VS project files;
  - minimal source brought over from gameframework;
  - demo app that opens an empty GL window.
- Initial third-party libs: glfw, opengl, loguru, EASTL, filesystem, flextGL, Remotery, string_id, lua, sol2.
- Brought over from gameframework: premake scripts, gamebase (some), math.
- Decided not to bring over from gameframework: datastructures.
- Strings: string hash functionality added (`StringHash`, `core/EmberStringHash.h`).
- CMake + vcpkg build replaced premake5 and the Lua build scripts (macOS Ninja and Xcode verified). C++ standard moved to C++20, `std::filesystem` replaced `wjakob/filesystem`, Lua 5.4 only (LuaJIT dropped), libs upgraded (glfw 3.5, EASTL 3.27, loguru 2.x, sol2 3.x). Linux branch added in `EmberPlatform.h` (untested).
- flextGL and Remotery are git submodules because they are too custom or are tools to be conan dependencies.

## Open
### Port from gameframework (see `gameframework-port.md`)
- Bring over code still wanted: fileio (some), graphics (some).
- Look at other gameframework code to bring over with a rethink: eventmanager, scripting, resourcecache, graphics, shaders, physics, sound, memory.

### Paths and strings
- Add GUID generation functionality.
- Investigate a way to not use paths at runtime.
- Investigate a way to not use strings at runtime (hashing was added, the rest is open).

### Third-party libs to research (none added yet)
bullet, openal (or SoLoud), imgui, convertutf, gliml, unittest++, libcurl, stb headers, enkiTS, imguizmo, tinycthread, clReflect.

### Event system (`src/events/`)
- Define the event manager class header functionality.
- Define the event data layout and API.
- Implement the `Event` base structure (exists in `src/events/Event.h`).
- Implement the event manager (`EventSystem` is still a skeleton).

### Features wanted (all *upcoming*)
- In-engine editor with imgui; expose tools through the in-game editor.
- Reloading of assets and scripts without restart.
- Lua scripting with the standard Lua lib only.
- Coroutines and a task-oriented threading system.
- Fully featured 3D math lib (add quaternions, raycasting).
- Fast, performant OpenGL rendering; explore rendering and shader techniques.
- More tools in addition to the glsl compiler.
- Component-based system.

### Build and tooling
- Verify the `windows-vs` and `linux-ninja` presets on real machines (*untested*).
- Split the single `ember` library into modules once the `core`/`app` include cycle is removed (*upcoming*).
- Replace Remotery with Tracy, and optionally flextGL with glad (*upcoming*). Remove string_id (planned): replace it with a small in-repo hash behind `StringHash`, and drop the `string_id` submodule and the `string_id` target in `cmake/ThirdParty.cmake`. Until then it is kept and its collision database stays off (*upcoming*). See `.ai/research/build-and-dependencies-evaluation.md`.
- Make warnings errors by default (`EMBER_WARNINGS_AS_ERRORS`, for example in the debug presets, still overridable) once Linux (GCC) and Windows (MSVC) build without warnings (*upcoming*). Today it is off by default and only the macOS Clang build is known to be clean.
- Real unit tests (*upcoming*).

### Known issues
- `STRING_HASH_DATABASE_ON` (string_id's collision-checking database) is not defined by the CMake build, so it is off everywhere (the old Premake build enabled it for Debug). Decision: leave it off, since string_id is to be removed (see the string_id item under Build and tooling).
- `Random::ValueF32()` in `src/math/Random.cpp` adds `0.5f` to a value in 0 to 1, so it returns 0.5 to 1.5. That looks wrong and needs a decision on the intended range.

## Reference reading
Terse reading notes from the maintainer, from a file named `GameEngArch2.md`. It most likely refers to *Game Engine Architecture, 2nd edition* (inferred from the name; the numbers are unexplained, and are likely chapter numbers and book line or page ranges). Kept as-is:
- Chapter 3: c++11 (105 to 112); floating point notation (114 to 117).
- Chapter 4: 3D math. Quaternions (200 to 210). A position, scale, rotation "Transform" structure (214, SQT).
- Chapter 5: (empty).
