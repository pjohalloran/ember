# Preprocessor defines

Every define that affects ember's build, grouped by who owns it. "Set in" says where the value comes from. Checked against the macOS Clang build (`macos-ninja`, Debug and Release, and the `lean` preset); Windows and Linux values are from reading the CMake files and are **untested**. Update this file when you add, remove or change a define.

The ember switches below are CMake options (see `CMakeLists.txt`). Pass them as `-DNAME=ON|OFF`, or use a preset (`build-and-test.md`).

## ember's own switches (CMake options)
| Define / option | Set in | What it does | Default |
|---|---|---|---|
| `EMBER_ENABLE_PROFILER` (option; also a `0`/`1` define on `ember`, and, through `Tracy::TracyClient`, `TRACY_ENABLE`) | `CMakeLists.txt`, `src/CMakeLists.txt` | On: `Tracy::TracyClient` is linked, and the `EMBER_PROFILE_*` macros (`core/EmberProfiler.h`) record samples. Off: the macros expand to nothing and Tracy is neither linked nor included | ON; OFF in the `lean` presets |
| `EMBER_MATH_TO_STRING` | `CMakeLists.txt`, `src/CMakeLists.txt` | The math types (`Vector3`, `Vector4`, `Point2`, `Point3`, `Matrix4`, `Plane`) get a working `ToString()` (returns `std::string`) and pull in `<sstream>`. Off: it returns an empty string | ON; OFF in `lean` |
| `EMBER_MATRIX_USE_CRAMER_INVERSE` | `CMakeLists.txt`, `src/CMakeLists.txt` | `Matrix4` inverse uses Cramer's rule (an Intel 1999 paper) instead of Laplace expansion. The unit tests pass with the option on (macOS, checked; also a CI job). A zero determinant now returns `false`, like the default inverse | OFF |
| `EMBER_BUILD_TESTS` | `CMakeLists.txt` | Builds the unit tests in `src/<area>/tests/`, adds the `tests` vcpkg feature (Catch2) and calls `enable_testing()`. Not a preprocessor define | ON (also in `lean` and `strict`) |
| `EMBER_SANITIZE` | `CMakeLists.txt`, `src/CMakeLists.txt` | Compiles and links ember (and so the tests and demo) with `-fsanitize=address,undefined` (and stops on any UBSan finding). Clang or GCC only, an error with MSVC. Third-party libraries are not instrumented. Not a preprocessor define | OFF; ON in the `sanitize` presets |
| `EMBER_WARNINGS_AS_ERRORS` | `cmake/Warnings.cmake` | Compiler warnings in ember's own code fail the build (see `build-and-test.md`). Not a define, a compile flag | OFF; ON in the `strict` presets |

## ember's own defines (not options)
| Define | Set in | What it does | Notes |
|---|---|---|---|
| `DEBUG` | `src/CMakeLists.txt` (Debug config) | Enables the OpenGL error checks (`GfCheckGlError`, `GfCheckGlErrorTrc`, `GF_CLEAR_GL_ERROR`) in `core/Ember.{h,cpp}`, which use `#if DEBUG`. Also turns on the `Hash()` collision check in `core/EmberStringHash.cpp` (logs an error if two different strings share a hash) | Debug only |
| `RELEASE` | `src/CMakeLists.txt` (Release config) | Nothing in `src/` uses it | Unknown purpose, see questions below |
| `NDEBUG` | `src/CMakeLists.txt` (Release), and CMake's default for RelWithDebInfo and MinSizeRel | Standard: turns off `assert` | Release |
| `TARGET_OS_MAC` | `src/CMakeLists.txt` on Apple | Picks the macOS branch in `core/EmberPlatform.h` (`#if TARGET_OS_MAC`) | Value 1 |
| `_WINDOWS`, `NOMINMAX`, `_CRT_SECURE_NO_WARNINGS` | `src/CMakeLists.txt` on Windows | `_WINDOWS` picks the Windows branch in `EmberPlatform.h` (which also accepts the compiler's `_WIN32`); `NOMINMAX` stops `windows.h` defining `min` and `max` macros; `_CRT_SECURE_NO_WARNINGS` silences MSVC's "unsafe function" warnings (C4996) | Untested |
| `__linux__` | the compiler | Picks the Linux branch in `EmberPlatform.h` | Untested (compiles in the math code only) |
| `GF_CHECK_GL_ERROR()`, `GF_CHECK_GL_ERROR_TRC( msg )`, `GF_CLEAR_GL_ERROR()` | `core/Ember.h` | Macros around the GL error helpers, kept from gameframework (`GF`) so the checks can be compiled out | The first two are always defined; the checks inside only run when `DEBUG` is set. No call sites found in `src/` |
| `PI`, `TWO_PI`, `PI_DIV_180`, `INV_PI_DIV_180`, `F32_ERROR_DELTA`, `F64_ERROR_DELTA`, `DegreesToRadians`, `RadiansToDegrees`, `HoursToDegrees`, `HoursToRadians`, `DegreesToHours`, `RadiansToHours` | `math/EmberMathUtils.h` | Math constants and conversion macros. `DegreesToRadians` yields a `double`, so cast the result. `TWO_PI` is `2.0 * PI` without parentheses, and `DegreesToHours( x )` has an unbalanced `)`, so don't use it | Always on |
| `STRCPY`, `mmioFOURCC`, `GLFW_FUNC_PRE` | `core/EmberPlatform.h` | Old gameframework helpers (a `strcpy` prototype, a four-character-code macro, `GLFWAPI`). No uses found in `src/` | Unknown whether to keep, see questions below |
| `GCC_NEW` | commented out in `EmberPlatform.h` | A custom `new` hook that was never turned on | Dead |
| `CMATH_N` | `math/Random.h` (`#undef` only) | Cleans up a macro from a system header | Always on |

## Third-party defines
| Define | Library | Set in | What it does | Default here |
|---|---|---|---|---|
| `TRACY_ENABLE` | Tracy | The `Tracy::TracyClient` CMake target (an interface define from the vcpkg package) | Turns Tracy on. Set only when `EMBER_ENABLE_PROFILER` links the target | 1 with the profiler on, not set with it off |
| `TRACY_OPENGL_DISABLE` | Tracy | Tracy's `TracyOpenGL.hpp` defines it itself on Apple | OpenGL GPU zones are off on macOS; ember does not include `TracyOpenGL.hpp` there (it also prints a `#warning`) | Apple only |
| `TRACY_ON_DEMAND`, `TRACY_NO_CRASH_HANDLER` | Tracy | Set by the vcpkg port's features. ember asks for none; the port default is `crash-handler` | On demand off: data is collected from start-up | n/a |
| `LOGURU_WITH_STREAMS=0`, `LOGURU_USE_FMTLIB=0` | loguru | The vcpkg loguru package's CMake target | printf-style logging only (`LOG_F`), no `LOG_S` streams, no fmt. This is why logging uses `%s` formats | As shown. loguru has more `LOGURU_*` switches (stacktraces, verbosity widths, and so on); ember sets none |
| `SOL_*` (for example `SOL_ALL_SAFETIES_ON`) | sol2 | Nothing sets them | sol2 runs with its defaults. The old `SOL_USING_CXX_LUA` lines were removed | Defaults |
| `EASTL_*` | EASTL | Nothing sets them | EASTL's defaults, plus the `operator new[]` hooks in `core/ember_eastl_memory.cpp` | Defaults |
| `GLFW_*` constants (for example `GLFW_OPENGL_CORE_PROFILE`) | glfw | glfw's header | Window hints used by `WindowSystem`. They are constants, not build switches. `GLFW_INCLUDE_NONE` is not used: `glad/glad.h` is included before glfw | n/a |
| `EMBER_GL_VERSION_MAJOR`, `EMBER_GL_VERSION_MINOR`, `EMBER_GL_CORE_PROFILE` | ember | `src/core/EmberPlatform.h` | The OpenGL version and profile `WindowSystem` asks for (4.1 core). Keep in step with the glad vcpkg feature, see `opengl-loader.md` | 4, 1, 1 |
| `LUA_*` | Lua | Lua's headers | Version info (`LUA_VERSION`). Nothing set by ember | n/a |
| `CMAKE_INTDIR` | CMake | The Ninja Multi-Config and Xcode generators | The current configuration name. Ignore it | n/a |
| `VCPKG_ROOT` | vcpkg | Your environment, read by the presets | Not a define: it is the path to the vcpkg checkout | n/a |

## Presets that turn them on or off
| Preset (per platform) | Changes |
|---|---|
| `macos-ninja`, `macos-xcode`, `linux-ninja`, `windows-vs` | The defaults above |
| `<platform>-strict` | `EMBER_WARNINGS_AS_ERRORS=ON` |
| `<platform>-lean` | `EMBER_ENABLE_PROFILER=OFF` and `EMBER_MATH_TO_STRING=OFF` |
| `macos-ninja-sanitize`, `linux-ninja-sanitize` | `EMBER_SANITIZE=ON` |

Strict and lean exist for `macos-ninja`, `linux-ninja` and `windows-vs`. Only the `macos-ninja` ones were built.

## Open questions for the maintainer
These are marked unknown until answered. Do not guess.
- `RELEASE`: is it still wanted? Nothing in `src/` reads it.
- `STRCPY`, `mmioFOURCC`, `GLFW_FUNC_PRE` and the `GF_*` macros: keep them, or remove them in the cleanup pass?
