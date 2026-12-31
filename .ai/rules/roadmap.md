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
- Libraries: see `dependencies.md` (all from vcpkg).
- CMake + vcpkg build with presets (macOS Ninja and Xcode verified), C++20. Linux branch added in `EmberPlatform.h` (built and tested in CI, not run by hand).
- Code style enforced with `.clang-format` and `.editorconfig` (see `build-and-test.md`).
- Strings: `StringHash` (`core/EmberStringHash.h`), an in-repo 64 bit FNV-1a hash with the `"text"_id` literal.
- Profiler: Tracy behind the `EMBER_PROFILE_*` macros in `core/EmberProfiler.h` (call sites never use profiler APIs directly). OpenGL GPU zones are off on macOS (Tracy disables them there) and untested on Windows and Linux.
- Unit tests: Catch2 + CTest, files in `src/<area>/tests/` (see `build-and-test.md`). Covers math, endian conversions, `StringHash`, `EmberVariant`, `EmberTimer`, `Event`, `FileSystem`, `Random` and input listener removal. CI runs them on Linux, Windows and macOS (green as of the Frustrum commit), plus a sanitizer job and a Cramer-inverse job on Linux.
- Fixed input listener removal, plane transforms, endian swaps and variant string bounds. Variant strings use a 255-byte buffer including the terminator; `SetString()` returns false on invalid input, and string `TryGetValue()` now requires the destination capacity.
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
- Verify the `windows-vs` and `linux-ninja` presets on real machines (CI builds and tests them, but nobody has run them by hand: *untested* locally).
- Split the single `ember` library into modules once the `core`/`app` include cycle is removed (*upcoming*).
- Make warnings errors by default (`EMBER_WARNINGS_AS_ERRORS`, for example in the debug presets, still overridable) once Linux (GCC) and Windows (MSVC) build without warnings (*upcoming*). Today it is off by default and only the macOS Clang build is known to be clean.
- `Event`, `EmberTimer` and the `RandomXxx` helpers now have overloads that take the time or a `Random` (the old ones use the global `Application`), which is how the tests run without an app.

### Web (browser) support: undecided
A browser build (Emscripten, WebGL2) is being considered but is **not decided or started**; ember stays desktop only for now. Agents must tell PJ, in their reply, whenever a decision or change has web implications, and offer the web-friendly option. Things that matter for a web build:
- Desktop OpenGL 4.1 and the glad loader (a browser needs GLES3/WebGL2, `#version 300 es` shaders).
- A blocking `while` main loop and `sleep_for` frame limiting (a browser needs one iteration per callback).
- Direct filesystem paths (`std::filesystem`, exe path); the browser has a virtual filesystem.
- Threads (need SharedArrayBuffer and special server headers), and new third-party deps that need desktop-only APIs (dlopen, sockets, native windowing).
- The vcpkg toolchain in the `base` preset (a web preset needs the Emscripten toolchain).

### Known issues
- Still open from the new tests: `BuildOrthographic()` maps `zMin` to -1 and `zMax` to +1, the opposite depth direction to OpenGL's `glOrtho` (intent unknown); `Matrix4()` default is all zeros, not the identity (probably fine, but a trap).
- `Random::ValueF32()` in `src/math/Random.cpp` adds `0.5f` to a value in 0 to 1, so it returns 0.5 to 1.5. That looks wrong and needs a decision on the intended range.

## Reference reading
Terse reading notes from the maintainer, from a file named `GameEngArch2.md`. It most likely refers to *Game Engine Architecture, 2nd edition* (inferred from the name; the numbers are unexplained, and are likely chapter numbers and book line or page ranges). Kept as-is:
- Chapter 3: c++11 (105 to 112); floating point notation (114 to 117).
- Chapter 4: 3D math. Quaternions (200 to 210). A position, scale, rotation "Transform" structure (214, SQT).
- Chapter 5: (empty).
