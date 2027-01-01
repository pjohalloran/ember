# Dependencies

Packages come from the pinned `vcpkg.json` baseline. Build instructions: [build-and-test.md](build-and-test.md).

| Package | Use and integration |
|---|---|
| `glfw3` | Window, input and OpenGL context |
| `eastl` | Containers/algorithms via `<EASTL/...>`; hooks in `core/ember_eastl_memory.cpp` use global `new[]` to match EASTL's `delete[]` |
| `loguru` | `LOG_F`/`DLOG_F` and checks; linked library, never define `LOGURU_IMPLEMENTATION` |
| `sol2`, `lua` | Scripting via `<sol/sol.hpp>`; documented baseline versions are sol2 3.5.0/Lua 5.5.1, checked with a small compatibility program, not real engine scripts |
| `tracy` | Client 0.15.0 via the default `profiler` manifest feature; `Tracy::TracyClient` only when `EMBER_ENABLE_PROFILER` is on |
| `glad` | Loader 0.1.36, feature `gl-api-41`, target `glad::glad`; see [opengl-loader.md](opengl-loader.md) |
| `catch2` | v3 via manifest feature `tests`; `Catch2::Catch2WithMain` links only to `ember-tests` |
| `std::filesystem` | Standard-library paths; use error-code overloads, not throwing ones |

## Rules

- Prefer header-only libraries, then static libraries; no dynamic libraries except OpenGL. Existing Windows triplets use DLLs; see [build caveats](build-and-test.md#windows-and-linux).
- Hide third-party types where practical. Existing exceptions include EASTL containers, loguru macros and filesystem paths.
- New dependencies need explicit maintainer approval. Add approved packages to the manifest/CMake, this table and README. Update packages through the baseline or an override and verify the build.
- Check the installed version and official documentation before assuming an API.
- Profiler calls go only through `core/EmberProfiler.h`'s `EMBER_PROFILE_*` macros, never Tracy directly. Names are identifiers, not strings; pair CPU BEGIN/END in the same scope or use scoped macros. Bind GL after context creation and collect after buffer swap. Viewer setup/status: [build guide](build-and-test.md#profiling).
