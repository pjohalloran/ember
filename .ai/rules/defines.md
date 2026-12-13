# Preprocessor defines

Every define that affects ember's build, grouped by who owns it. "Set in" says where the value comes from. Checked against the macOS Clang build (`macos-ninja`, Debug and Release, and the `lean` preset); Windows and Linux values are from reading the CMake files and are **untested**. Update this file when you add, remove or change a define.

The ember switches below are CMake options (see `CMakeLists.txt`). Pass them as `-DNAME=ON|OFF`, or use a preset (`build-and-test.md`).

## ember's own switches (CMake options)
| Define / option | Set in | What it does | Default |
|---|---|---|---|
| `EMBER_ENABLE_PROFILER` (option; sets `RMT_ENABLED` and `RMT_USE_OPENGL`) | `CMakeLists.txt`, `cmake/ThirdParty.cmake` | On: Remotery records profiler samples. Off: `RMT_ENABLED=0`, so the `rmt_` calls in the engine compile to no-ops. Remotery is built either way | ON; OFF in the `lean` presets |
| `EMBER_MATH_TO_STRING` | `CMakeLists.txt`, `src/CMakeLists.txt` | The math types (`Vector3`, `Vector4`, `Point2`, `Point3`, `Matrix4`, `Plane`) get a working `ToString()` (returns `std::string`) and pull in `<sstream>`. Off: it returns an empty string | ON; OFF in `lean` |
| `EMBER_MATRIX_USE_CRAMER_INVERSE` | `CMakeLists.txt`, `src/CMakeLists.txt` | `Matrix4` inverse uses Cramer's rule (an Intel 1999 paper) instead of Laplace expansion. It compiles with the option on, but I haven't tested that it gives the same results | OFF |
| `EMBER_WARNINGS_AS_ERRORS` | `cmake/Warnings.cmake` | Compiler warnings in ember's own code fail the build (see `build-and-test.md`). Not a define, a compile flag | OFF; ON in the `strict` presets |

## ember's own defines (not options)
| Define | Set in | What it does | Notes |
|---|---|---|---|
| `DEBUG` | `src/CMakeLists.txt` (Debug config) | Enables the OpenGL error checks (`GfCheckGlError`, `GfCheckGlErrorTrc`, `GF_CLEAR_GL_ERROR`) in `core/Ember.{h,cpp}`, which use `#if DEBUG` | Debug only |
| `RELEASE` | `src/CMakeLists.txt` (Release config) | Nothing in `src/` uses it | Unknown purpose, see questions below |
| `NDEBUG` | `src/CMakeLists.txt` (Release), and CMake's default for RelWithDebInfo and MinSizeRel | Standard: turns off `assert` | Release |
| `TARGET_OS_MAC` | `src/CMakeLists.txt` on Apple | Picks the macOS branch in `core/EmberPlatform.h` (`#if TARGET_OS_MAC`) | Value 1 |
| `_WINDOWS`, `NOMINMAX` | `src/CMakeLists.txt` on Windows | `_WINDOWS` picks the Windows branch in `EmberPlatform.h`; `NOMINMAX` stops `windows.h` defining `min` and `max` macros | Untested |
| `__linux__` | the compiler | Picks the Linux branch in `EmberPlatform.h` | Untested |
| `STRING_HASH_DATABASE_ON` | nothing defines it | In `core/EmberStringHash.{h,cpp}` it would make `Hash()` log and rethrow a `string_id` collision error (a `try/catch/throw`, against the no-exceptions rule). The branch goes away with `string_id` (see `roadmap.md`) | Off everywhere |
| `GF_CHECK_GL_ERROR()`, `GF_CHECK_GL_ERROR_TRC( msg )`, `GF_CLEAR_GL_ERROR()` | `core/Ember.h` | Macros around the GL error helpers, kept from gameframework (`GF`) so the checks can be compiled out | The first two are always defined; the checks inside only run when `DEBUG` is set. No call sites found in `src/` |
| `PI`, `TWO_PI`, `PI_DIV_180`, `INV_PI_DIV_180`, `F32_ERROR_DELTA`, `F64_ERROR_DELTA`, `DegreesToRadians`, `RadiansToDegrees`, `HoursToDegrees`, `HoursToRadians`, `DegreesToHours`, `RadiansToHours` | `math/EmberMathUtils.h` | Math constants and conversion macros. `DegreesToRadians` yields a `double`, so cast the result. `TWO_PI` is `2.0 * PI` without parentheses, and `DegreesToHours( x )` has an unbalanced `)`, so don't use it | Always on |
| `STRCPY`, `mmioFOURCC`, `GLFW_FUNC_PRE` | `core/EmberPlatform.h` | Old gameframework helpers (a `strcpy` prototype, a four-character-code macro, `GLFWAPI`). No uses found in `src/` | Unknown whether to keep, see questions below |
| `GCC_NEW` | commented out in `EmberPlatform.h` | A custom `new` hook that was never turned on | Dead |
| `CMATH_N` | `math/Random.h` (`#undef` only) | Cleans up a macro from a system header | Always on |

## Third-party defines
| Define | Library | Set in | What it does | Default here |
|---|---|---|---|---|
| `RMT_ENABLED`, `RMT_USE_OPENGL` | Remotery | CMake (`cmake/ThirdParty.cmake`), with a fallback `#ifndef` in `EmberPlatform.h` | Master switch and the OpenGL sampling backend | 1 and 1 with the profiler on, 0 and 0 off |
| `RMT_USE_D3D11`, `RMT_USE_METAL`, `RMT_USE_CUDA`, `RMT_USE_TINYCRT` | Remotery | Remotery's own header | Other backends. Not set by ember | 0 (the Premake build used to patch the header to turn some on) |
| `LOGURU_WITH_STREAMS=0`, `LOGURU_USE_FMTLIB=0` | loguru | The vcpkg loguru package's CMake target | printf-style logging only (`LOG_F`), no `LOG_S` streams, no fmt. This is why logging uses `%s` formats | As shown. loguru has more `LOGURU_*` switches (stacktraces, verbosity widths, and so on); ember sets none |
| `FOONATHAN_STRING_ID_DATABASE`, `FOONATHAN_STRING_ID_MULTITHREADED`, `FOONATHAN_STRING_ID_ATOMIC_HANDLER` | string_id | Its own CMake options, written to `config_impl.hpp` in the build folder | The string database is active and thread safe. Note `EmberStringHash.h` would also define the first two when `STRING_HASH_DATABASE_ON` is set | 1, 1 and 1 |
| `FOONATHAN_IMPL_HAS_*` (`NOEXCEPT`, `CONSTEXPR`, `LITERAL`, `OVERRIDE`) | string_id | Its CMake compiler checks | Feature detection | All 1 |
| `SOL_*` (for example `SOL_ALL_SAFETIES_ON`) | sol2 | Nothing sets them | sol2 runs with its defaults. The old `SOL_USING_CXX_LUA` lines were removed | Defaults |
| `EASTL_*` | EASTL | Nothing sets them | EASTL's defaults, plus the `operator new[]` hooks in `core/ember_eastl_memory.cpp` | Defaults |
| `GLFW_*` constants (for example `GLFW_OPENGL_CORE_PROFILE`) | glfw | glfw's header | Window hints used by `WindowSystem`. They are constants, not build switches. `GLFW_INCLUDE_NONE` is not used: `flextGL.h` is included before glfw | n/a |
| `FLEXT_*` (for example `FLEXT_MAJOR_VERSION`, `FLEXT_CORE_PROFILE`) | flextGL | The generated `src/flextGL/flextGL.h` | The OpenGL version and profile the loader was generated for (4.1 core). Change with `opengl-loader.md` | 4, 1, core |
| `LUA_*` | Lua | Lua's headers | Version info (`LUA_VERSION`). Nothing set by ember | n/a |
| `CMAKE_INTDIR` | CMake | The Ninja Multi-Config and Xcode generators | The current configuration name. Ignore it | n/a |
| `VCPKG_ROOT` | vcpkg | Your environment, read by the presets | Not a define: it is the path to the vcpkg checkout | n/a |

## Presets that turn them on or off
| Preset (per platform) | Changes |
|---|---|
| `macos-ninja`, `macos-xcode`, `linux-ninja`, `windows-vs` | The defaults above |
| `<platform>-strict` | `EMBER_WARNINGS_AS_ERRORS=ON` |
| `<platform>-lean` | `EMBER_ENABLE_PROFILER=OFF` and `EMBER_MATH_TO_STRING=OFF` |

Strict and lean exist for `macos-ninja`, `linux-ninja` and `windows-vs`. Only the `macos-ninja` ones were built.

## Open questions for the maintainer
These are marked unknown until answered. Do not guess.
- `RELEASE`: is it still wanted? Nothing in `src/` reads it.
- `STRCPY`, `mmioFOURCC`, `GLFW_FUNC_PRE` and the `GF_*` macros: keep them, or remove them in the cleanup pass?
