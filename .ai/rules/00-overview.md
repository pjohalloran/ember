# ember: overview and layout

ember is a hobby game engine, a rewrite of an older engine (`gameframework`) with lessons learned. It is a learning project: simplicity and understanding matter more than features. For the `@author` tag in new file headers, copy the one in a neighbouring file.

## Goals (full list in `roadmap.md`)
- Desktop only, equally good on macOS, Windows and Linux.
- Simplicity. Performance, with data-oriented design as priority 1.
- Minimal, useful third-party libs: headers preferred, static libs at a stretch, no dynamic libs except OpenGL. Libs are hidden behind abstractions unless they are easy to understand.
- C/C++ without exceptions, no deep object hierarchies in critical code, few classes.
- Wanted later (not built yet): in-engine imgui editor, hot reload of assets and scripts, Lua scripting with the standard Lua lib, coroutines and a task-based threading system, a fuller 3D math lib (quaternions, raycasting), fast OpenGL rendering, component-based design.

## Status today
Early stage. It builds with CMake (C++20) and opens a GLFW window with an OpenGL 4.1 core context, runs a list of "systems" each frame, and has a basic math lib and event types. `ember-test` is a demo `main.cpp`, not a test suite. `roadmap.md` tracks progress; read it before large work.

## Repo layout
| Path | What it is |
|---|---|
| `src/core/` | Basic types (`I32`, `F32`, ...), platform header, `StringHash` (string_id wrapper), `EmberVariant`, timer, EASTL allocator hooks (`ember_eastl_memory.cpp`) |
| `src/app/` | `EmberApp` (owns and runs the systems), `AbstractSystem`, and the Window, Time, Render, Logging and Profiler systems |
| `src/events/` | `Event` (id plus up to 8 `EmberVariant` args) and `EventSystem` (still a skeleton) |
| `src/file/` | `FileSystem` (exe path, uses `std::filesystem`) |
| `src/input/` | `InputSystem` and listener interfaces for keyboard, mouse and gamepad |
| `src/scripting/` | `ScriptingSystem` (sol2 plus Lua 5.4) |
| `src/math/` | Vector3/4, Point2/3, Matrix4, Plane, Frustum, BoundingSphere/Cube, Random |
| `src/ember-test/` | Demo console app (`main.cpp`) |
| `src/flextGL/` | Generated OpenGL loader (see `opengl-loader.md`) |
| `src/thirdparty/` | Git submodules (read-only): string_id, Remotery, flextGL (generator). Everything else comes from vcpkg |
| `CMakeLists.txt`, `CMakePresets.json`, `vcpkg.json`, `cmake/` | The build (see `build-and-test.md`) |
| `.ai/`, `AGENTS.md`, `CLAUDE.md` | Agent rules (this folder) |

Generated and ignored, do not commit: `build/` (CMake output and the vcpkg install tree).

## Architecture in brief
- C++ namespaces mirror folders: `ember::core`, `ember::app`, `ember::events`, `ember::file`, `ember::input`, `ember::math`, `ember::scripting`.
- `EmberApp` (in `src/app/EmberApp.cpp`) creates every system with an init priority and an update priority, sorts them, then calls `VInitialize` in init order, `VUpdate` in update order, and `VShutdown` in reverse init order. A global `Application` pointer gives access to the app (and to the string hash database).
- Every system derives from `AbstractSystem` and implements `VInitialize`, `VUpdate`, `VShutdown`, `VGetSystemName`.
- Systems are plain owning raw pointers, created with `new` in the app constructor and deleted in its destructor. There is no ownership library.
