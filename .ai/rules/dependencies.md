# Dependencies

All libs are git submodules in `src/thirdparty/` (see `.gitmodules`) and are built or copied into `include/` and `lib/` by `projects/thirdparty_build_scripts/<lib>.lua`. Never edit submodule contents.

| Lib | Use |
|---|---|
| glfw | Window, input, OpenGL context |
| flextGL | OpenGL function loader (generated, checked in under `src/flextGL/`) |
| EASTL | Containers and algorithms (`eastl::vector`, `eastl::hash_map`, `eastl::sort`) |
| loguru | Logging (`LOG_F`, `DLOG_F`) and checks (`DCHECK_*_F`) |
| Remotery | Profiler (opt in through the `Remotery.*` options) |
| filesystem (wjakob) | `filesystem::path` |
| string_id (foonathan) | `StringHash`, the `"text"_id` literal |
| sol2 | Lua bindings |
| lua / luajit | Scripting runtime (`sol2.Config` chooses) |

## Rules
- Prefer header-only libs, then static libs. No dynamic libs except OpenGL.
- Hide third-party types behind an ember abstraction or typedef where practical (see `StringHash` in `src/core/EmberStringHash.h`). Exceptions exist (`eastl::` containers, `filesystem::path`, loguru macros are used directly).
- A new dependency needs explicit maintainer approval, a submodule entry, a build script in `projects/thirdparty_build_scripts/`, and a line in this table and the README. The `.gitmodules` file notes the TODO's research list (bullet, openal or SoLoud, imgui, stb, enkiTS, ...); none is added yet.
- Check a lib's version in its submodule before assuming an API. Use official docs, not memory.
- **Upcoming:** a dependency audit (versions, licences, what can go) and CMake-based fetching. `notes/TODO.md` mentions conan, but conan is not used today.
