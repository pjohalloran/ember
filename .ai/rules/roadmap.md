# Roadmap and status

Read before large work. Update affected status in the same change. Mark unbuilt work **upcoming** and unverified behavior **untested**. Dated cleanup candidates live in [../notes/](../notes/), not in the rules.

## Goals

- Desktop macOS, Windows and Linux; simplicity and data-oriented performance.
- Plain data and shallow hierarchies; no exceptions or RTTI (see [code-style.md](code-style.md)).
- Minimal dependencies, hidden where practical; prefer header-only, then static libraries (see [dependencies.md](dependencies.md)).

## Implemented

- CMake/vcpkg, GLFW window and OpenGL 4.1 core context, ordered systems, math ported from gameframework, event data, input listeners and Lua configuration.
- String hashing, variants, timers, working-directory paths and Tracy through `EMBER_PROFILE_*`.
- Catch2 tests cover math, endian conversions, hashing, variants, timers, events, filesystem, randomness and input listener removal. Results and platform/CI verification details live in [build-and-test.md](build-and-test.md#verification).
- Fixed listener removal, plane transforms, endian swaps and variant string bounds. Variant strings hold 254 characters plus a terminator; `SetString()` reports failure and string `TryGetValue()` requires destination capacity.
- `Random::ValueF32()` returns 0–1 inclusive; its range regression test is no longer marked as an expected failure.
- Fixed hour/angle conversion macros and `TWO_PI` expression precedence. `Matrix4()` now defaults to identity; `Matrix4( 0.0f )` and `Zero()` provide zero matrices.
- Renamed a test buffer that collided with Windows' `small` macro, and matched EASTL allocation hooks to its `delete[]` deallocation after CI sanitizer failures.

## Open

- **Porting:** selected fileio/graphics code; rethink eventmanager, scripting, resourcecache, shaders, physics, sound and memory. See [gameframework-port.md](gameframework-port.md). Datastructures will not be ported; EASTL replaces them.
- **Events:** finalize the manager and data API. `Event` exists; `EventSystem` is still a skeleton.
- **Identifiers:** GUID generation; reduce runtime paths and strings beyond the existing hashes.
- **Engine features (upcoming):** imgui editor, asset/script reloading, Lua integration beyond configuration using standard libraries, coroutines/task threading, quaternions/raycasting, rendering/shaders, tools beyond the GLSL compiler, and components.
- **Build:** run Windows/Linux demos by hand; split libraries after removing the core/app include cycle; default to warnings-as-errors once GCC and MSVC are warning-clean. A Windows Ninja preset is upcoming.
- **Dependency research only; none added:** bullet, openal/SoLoud, imgui, convertutf, gliml, unittest++, libcurl, stb, enkiTS, imguizmo, tinycthread, clReflect.

## Known issues and undecided behavior

- `BuildOrthographic()` maps `zMin` to -1 and `zMax` to +1, opposite OpenGL's `glOrtho` depth direction; intended convention is undecided.

## Web support: undecided

No browser port is started. When a decision or change has web implications, tell PJ and offer the web-friendly option. Relevant differences:

- OpenGL 4.1/glad versus GLES3/WebGL2 and `#version 300 es` shaders.
- Blocking loop/frame sleeps versus one iteration per browser callback.
- Native paths versus a virtual filesystem; threads need SharedArrayBuffer/server headers.
- Desktop-only dependencies and the vcpkg toolchain versus an Emscripten toolchain.

## Reference reading

Inherited notes, probably *Game Engine Architecture, 2nd edition*; the number meanings are unknown: C++11 (105–112), floating point (114–117), quaternions (200–210), SQT transforms (214).
