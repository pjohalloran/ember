# Roadmap and status

Read before large work. Update affected status in the same change. Mark unbuilt work **upcoming** and unverified behavior **untested**. Open cleanup candidates live in [../notes/](../notes/), not in the rules.

The private Miro board holds the editable roadmap, task queue, priorities and current task status. This file records current implementation facts, open technical work and constraints; it does not duplicate the Kanban backlog. Broader future goals on the board are **upcoming**, not implemented behavior. Agents and Dot consult both sources; the project manager selects and starts tasks. Follow [workflow.md](workflow.md) for task status, private access, review and handoffs. Keep private Miro URLs out of Markdown and ask the project manager for access details when unknown.

## Goals

- Desktop macOS, Windows and Linux; simplicity and data-oriented performance.
- Plain data and shallow hierarchies; no exceptions or RTTI (see [code-style.md](code-style.md)).
- Minimal dependencies, hidden where practical; prefer header-only, then static libraries (see [dependencies.md](dependencies.md)).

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

No browser port is started. When a decision or change has web implications, tell the project manager and offer the web-friendly option. Relevant differences:

- OpenGL 4.1/glad versus GLES3/WebGL2 and `#version 300 es` shaders.
- Blocking loop/frame sleeps versus one iteration per browser callback.
- Native paths versus a virtual filesystem; threads need SharedArrayBuffer/server headers.
- Desktop-only dependencies and the vcpkg toolchain versus an Emscripten toolchain.
