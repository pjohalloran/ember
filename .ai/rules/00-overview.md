# ember: overview and layout

ember is a hobby desktop C++20 game engine. Simplicity and understanding matter more than features. Read [roadmap.md](roadmap.md) for goals, status and open work.

## Layout

| Path | Contents |
|---|---|
| `src/core/` | Types, platform header, 64-bit FNV-1a `StringHash` and `"text"_id`, variant, timer, EASTL allocator hooks |
| `src/app/` | `EmberApp`, `AbstractSystem`, Window, Time, Render, Logging and Profiler systems |
| `src/events/` | `Event` (up to 8 variant arguments); `EventSystem` is a skeleton |
| `src/file/` | `FileSystem`, currently exposing the working directory through `std::filesystem` |
| `src/input/` | Input system and keyboard, mouse and gamepad listeners |
| `src/scripting/` | sol2/Lua configuration and scripting system |
| `src/math/` | Vectors, points, Matrix4, Plane, Frustum, bounding volumes and Random |
| `src/ember-demo/` | Interactive demo; opens a GLFW window with an OpenGL 4.1 core context |
| `src/<area>/tests/` | Catch2 unit tests |
| `cmake/`, `scripts/`, root build files | [Build and test](build-and-test.md) |
| `.ai/`, `AGENTS.md`, `CLAUDE.md` | Shared rules, skills and unfinished-work handoffs; `CLAUDE.md` imports the entry point. See [workflow](workflow.md) for coordination and durable decisions |

Generated `build/` output, including the vcpkg install tree, is ignored and must not be committed.

## Architecture

- Namespaces mirror folders under `ember::`.
- `EmberApp` owns systems as raw pointers, creates them with `new` and deletes them in its destructor. Each derives from `AbstractSystem` and implements `VInitialize`, `VUpdate`, `VShutdown` and `VGetSystemName`.
- Systems initialize by init priority, update by update priority and shut down in reverse init order. The global `Application` points to the app.
- One static `ember` library currently contains all modules because `core` and `app` include each other.
