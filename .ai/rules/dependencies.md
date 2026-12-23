# Dependencies

Most libraries come from vcpkg (manifest mode, `vcpkg.json`, pinned by `builtin-baseline`). See `build-and-test.md` for how to build.

| Lib | Source | Use |
|---|---|---|
| glfw | vcpkg `glfw3` | Window, input, OpenGL context |
| EASTL | vcpkg `eastl` | Containers and algorithms (`eastl::vector`, `eastl::hash_map`, `eastl::sort`). Headers are included as `<EASTL/...>` |
| loguru | vcpkg `loguru` | Logging (`LOG_F`, `DLOG_F`) and checks (`DCHECK_*_F`). Built as a library: don't define `LOGURU_IMPLEMENTATION` |
| sol2 | vcpkg `sol2` | Lua bindings, included as `<sol/sol.hpp>`. Needs C++17 or later |
| lua | vcpkg `lua` (5.5.1 at the current baseline) | Scripting runtime. Lua 5.5 with sol2 3.5.0 was checked with a small test program, not with real engine scripts. |
| Tracy | vcpkg `tracy` (0.15.0 at the current baseline; client library only), in the `profiler` feature of `vcpkg.json` (default on). With `EMBER_ENABLE_PROFILER` off, CMake skips that feature, so Tracy is not installed or needed | Profiler (`EMBER_ENABLE_PROFILER` CMake option, links `Tracy::TracyClient`, which defines `TRACY_ENABLE`). Included only by `src/core/EmberProfiler.h`: engine code calls the `EMBER_PROFILE_*` macros, never Tracy directly. The viewer is a separate native app, see `build-and-test.md` |
| glad (0.1.36) | vcpkg, feature `gl-api-41`, `find_package( glad CONFIG )`, target `glad::glad` | OpenGL 4.1 function loader (see `opengl-loader.md`). |
| Catch2 (v3) | vcpkg `catch2`, in the `tests` feature of `vcpkg.json`; `find_package( Catch2 3 CONFIG )` when `EMBER_BUILD_TESTS` is on, targets `Catch2::Catch2WithMain` | Unit tests in `src/<area>/tests/` (see `build-and-test.md`). Linked only by `ember-tests`, never by the engine |
| `std::filesystem` | C++ standard library | Paths (`FileSystem`). Use the `std::error_code` overloads, no exceptions |

## Rules
- Profiling: call sites use the `EMBER_PROFILE_*` macros from `core/EmberProfiler.h` (`CREATE`, `DESTROY`, `FRAME_MARK`, `BIND_OPENGL`, `UNBIND_OPENGL`, `GPU_COLLECT`, `BEGIN_CPU( name )`/`END_CPU( name )`, `SCOPED_CPU`, `SCOPED_OPENGL`), never Tracy directly. Sample names are identifiers, not strings. Swapping the profiler means changing that one header.
- Prefer header-only libs, then static libs. No dynamic libs except OpenGL.
- Hide third-party types behind an ember abstraction or typedef where practical. Exceptions exist (`eastl::` containers, loguru macros, `std::filesystem::path` are used directly).
- A new dependency needs explicit maintainer approval. Prefer adding it to `vcpkg.json` and a `find_package` in the top-level `CMakeLists.txt`. Add a line to this table and the README.
- Updating a vcpkg package means changing `builtin-baseline` (or an `overrides` entry) in `vcpkg.json` and checking the build.
- Check a lib's version before assuming an API. Use official docs, not memory.
