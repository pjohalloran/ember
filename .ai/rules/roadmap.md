# Roadmap and status

Living list of what is done and what is open. Migrated from the former `notes/TODO.md` and `notes/DONE.md` (the `notes/` folder no longer exists). Agents: read this before large work. When you finish or add an item, update it in the same change. Items marked *(upcoming)* are not built yet, so never describe them as existing.

## Goals
- Desktop only. Run equally well on macOS, Windows and Linux.
- Simplicity.
- Performance, with data-oriented design as priority 1.
- Minimal, useful third-party libs. Libs come from vcpkg.
- Third-party header-only libs preferred, static libs at a stretch, no dynamic libs (except OpenGL).
- Third-party libs hidden behind abstractions, called directly only when they are understandable.
- C/C++ with no exceptions, no deep object hierarchies in critical parts, minimal classes.

## Done
- Demo that opens a window and an OpenGL 4.1 core context (glfw, glad), with a minimal source base and math brought over from gameframework.
- Libraries: glfw, glad, loguru, EASTL, `std::filesystem`, sol2, Lua, Tracy. All come from vcpkg (see `dependencies.md`).
- CMake + vcpkg build with presets (macOS Ninja and Xcode verified), C++20. Linux branch added in `EmberPlatform.h` (untested).
- Code style enforced with `.clang-format` and `.editorconfig` (see `build-and-test.md`).
- Strings: `StringHash` (`core/EmberStringHash.h`), an in-repo 64 bit FNV-1a hash with the `"text"_id` literal.
- Profiler: Tracy behind the `EMBER_PROFILE_*` macros in `core/EmberProfiler.h` (call sites never use profiler APIs directly). OpenGL GPU zones are off on macOS (Tracy disables them there) and untested on Windows and Linux.
- Unit test setup: Catch2 + CTest, test files in `src/<area>/tests/`, CI runs `ctest` on every job (verified on macOS only; Linux and Windows run for the first time in CI). 53 test cases so far: basic types, `StringHash`, `EmberVariant`, `FileSystem`, `Vector3`/`Vector4`, `Point2`/`Point3`, `Matrix4`, `Plane`, `Random`.
- Decided not to bring over from gameframework: datastructures.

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
- Make warnings errors by default (`EMBER_WARNINGS_AS_ERRORS`, for example in the debug presets, still overridable) once Linux (GCC) and Windows (MSVC) build without warnings (*upcoming*). Today it is off by default and only the macOS Clang build is known to be clean.
- Port the remaining math tests (Frustum, bounding types, Matrix4 Cramer variant). `Event` and `EmberTimer` cannot be tested yet: their code reads the global `Application` pointer (for the time), so a test needs an `EmberApp` or a time source passed in (see `gameframework-port.md`). Later: sanitizer (ASan/UBSan) CI job.

### Web (browser) support: undecided
A browser build (Emscripten, WebGL2) is being considered but is **not decided or started**; ember stays desktop only for now. Agents must tell PJ, in their reply, whenever a decision or change has web implications, and offer the web-friendly option. Things that matter for a web build:
- Desktop OpenGL 4.1 and the glad loader (a browser needs GLES3/WebGL2, `#version 300 es` shaders).
- A blocking `while` main loop and `sleep_for` frame limiting (a browser needs one iteration per callback).
- Direct filesystem paths (`std::filesystem`, exe path); the browser has a virtual filesystem.
- Threads (need SharedArrayBuffer and special server headers), and new third-party deps that need desktop-only APIs (dlopen, sockets, native windowing).
- The vcpkg toolchain in the `base` preset (a web preset needs the Emscripten toolchain).

### Known issues
- Found by the new tests (each has a test marked `[!shouldfail]` or a comment in `src/*/tests/`): `CalculateNormal()` in `Point3.cpp` returns the negative of the counterclockwise normal its doc promises; `Lerp( Vector3 ... )` and `Point3Lerp()` are declared but never defined (link error if called); `RandomVector3()` needs the global `Application` pointer so it crashes without an app; `BuildOrthographic()` maps `zMin` to -1 and `zMax` to +1, the opposite depth direction to OpenGL's `glOrtho` (intent unknown); `Matrix4()` default is all zeros, not the identity (probably fine, but a trap).
- `Random::ValueF32()` in `src/math/Random.cpp` adds `0.5f` to a value in 0 to 1, so it returns 0.5 to 1.5. That looks wrong and needs a decision on the intended range.

## Reference reading
Terse reading notes from the maintainer, from a file named `GameEngArch2.md`. It most likely refers to *Game Engine Architecture, 2nd edition* (inferred from the name; the numbers are unexplained, and are likely chapter numbers and book line or page ranges). Kept as-is:
- Chapter 3: c++11 (105 to 112); floating point notation (114 to 117).
- Chapter 4: 3D math. Quaternions (200 to 210). A position, scale, rotation "Transform" structure (214, SQT).
- Chapter 5: (empty).
