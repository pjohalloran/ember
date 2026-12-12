# Dependencies

Most libraries come from vcpkg (manifest mode, `vcpkg.json`, pinned by `builtin-baseline`). A few are git submodules in `src/thirdparty/` (see `.gitmodules`) or checked in. Never edit submodule contents. See `build-and-test.md` for how to build.

| Lib | Source | Use |
|---|---|---|
| glfw | vcpkg `glfw3` | Window, input, OpenGL context |
| EASTL | vcpkg `eastl` | Containers and algorithms (`eastl::vector`, `eastl::hash_map`, `eastl::sort`). Headers are included as `<EASTL/...>` |
| loguru | vcpkg `loguru` | Logging (`LOG_F`, `DLOG_F`) and checks (`DCHECK_*_F`). Built as a library: don't define `LOGURU_IMPLEMENTATION` |
| sol2 | vcpkg `sol2` | Lua bindings, included as `<sol/sol.hpp>`. Needs C++17 or later |
| lua | vcpkg `lua` (5.5.1 at the current baseline) | Scripting runtime. Lua 5.5 with sol2 3.5.0 was checked with a small test program, not with real engine scripts. LuaJIT is not used |
| string_id (foonathan) | submodule, built with `add_subdirectory` | `StringHash`, the `"text"_id` literal. Not in vcpkg |
| Remotery | submodule, plain C files | Profiler (`EMBER_ENABLE_PROFILER` CMake option). Not in vcpkg. Replacing it with Tracy is **upcoming** |
| flextGL | generated loader checked in under `src/flextGL/`; the submodule is only the generator | OpenGL 4.1 core function loader (see `opengl-loader.md`). Replacing it with glad is **upcoming** and optional |
| `std::filesystem` | C++ standard library | Paths (`FileSystem`). Use the `std::error_code` overloads, no exceptions |

## Rules
- Prefer header-only libs, then static libs. No dynamic libs except OpenGL.
- Hide third-party types behind an ember abstraction or typedef where practical (see `StringHash` in `src/core/EmberStringHash.h`). Exceptions exist (`eastl::` containers, loguru macros, `std::filesystem::path` are used directly).
- A new dependency needs explicit maintainer approval. Prefer adding it to `vcpkg.json` and a `find_package` in the top-level `CMakeLists.txt`. If vcpkg does not have it, use a submodule and a target in `cmake/ThirdParty.cmake`. Add a line to this table and the README.
- Updating a vcpkg package means changing `builtin-baseline` (or an `overrides` entry) in `vcpkg.json` and checking the build.
- Check a lib's version before assuming an API. Use official docs, not memory.
- **Upcoming:** removing the string_id dependency (a small in-repo hash) and switching Remotery to Tracy. See `.ai/research/build-and-dependencies-evaluation.md` for the evaluation.
