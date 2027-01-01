# Build options and defines

Update this inventory when a define changes. CMake options use `-DNAME=ON|OFF`; [build-and-test.md](build-and-test.md) owns commands and verification status. Exact flags/feature wiring live in the referenced source files.

## CMake options

Root `CMakeLists.txt` declares options except warnings, declared in `cmake/Warnings.cmake`. `src/CMakeLists.txt` propagates engine defines to consumers.

| Option | Default | Effect |
|---|---|---|
| `EMBER_ENABLE_PROFILER` | ON | Sets a 0/1 define; links Tracy/default `profiler` manifest feature when on. Off: empty profiler macros, no Tracy dependency. Standalone header fallback is 0. |
| `EMBER_MATH_TO_STRING` | ON | Defines the macro when on: math `ToString()` works and includes streams. Off: returns an empty string. |
| `EMBER_MATRIX_USE_CRAMER_INVERSE` | OFF | Defines the macro when on: Cramer rather than Laplace Matrix4 inverse. Both reject zero determinants. |
| `EMBER_BUILD_TESTS` | ON | Adds manifest `tests` feature, Catch2 and `ember-tests`; no C++ define. |
| `EMBER_SANITIZE` | OFF | ASan+UBSan for engine/tests/demo; UBSan findings stop execution. Clang/GCC only, not dependencies; no C++ define. |
| `EMBER_WARNINGS_AS_ERRORS` | OFF | Errors for own-target warnings; GCC null-dereference exception. No C++ define. |

Strict presets enable warnings-as-errors. Lean disables profiler/math strings while keeping tests. Sanitizer presets enable `EMBER_SANITIZE`. Variants/platforms: [build guide](build-and-test.md#requirements-and-presets).

## Engine/platform defines

| Define | Source and purpose |
|---|---|
| `DEBUG` | Debug config in `src/CMakeLists.txt`; enables legacy GL checks and Hash collision diagnostics |
| `NDEBUG`, `RELEASE` | Release config; `NDEBUG` disables standard asserts (also CMake's optimized configurations). `RELEASE` has no readers in `src/`. |
| `TARGET_OS_MAC=1` | Apple branch of `src/CMakeLists.txt`; selects platform header branch |
| `_WINDOWS`, `NOMINMAX`, `_CRT_SECURE_NO_WARNINGS` | Windows branch; platform selection, no min/max macros, no CRT deprecation warnings. `_WIN32` is also accepted. |
| `__linux__` | Compiler-defined; selects Linux platform branch |
| `EMBER_GL_VERSION_MAJOR`, `EMBER_GL_VERSION_MINOR`, `EMBER_GL_CORE_PROFILE` | `core/EmberPlatform.h`: 4, 1, 1; align with [glad](opengl-loader.md) |
| `GF_CHECK_GL_ERROR`, `GF_CHECK_GL_ERROR_TRC`, `GF_CLEAR_GL_ERROR` | `core/Ember.h`; legacy GL check wrappers, work inside `DEBUG`; no call sites found |
| `PI`, `TWO_PI`, `PI_DIV_180`, `INV_PI_DIV_180`, `F32_ERROR_DELTA`, `F64_ERROR_DELTA` | `math/EmberMathUtils.h`; constants and comparison tolerances, with `TWO_PI` parenthesized for compound expressions |
| `DegreesToRadians`, `RadiansToDegrees`, `HoursToDegrees`, `HoursToRadians`, `DegreesToHours`, `RadiansToHours` | Same header; conversions yield double. One hour is 15 degrees; a full turn is 24 hours. |
| `STRCPY`, `mmioFOURCC`, `GLFW_FUNC_PRE` | Legacy platform helpers with no users found; retention undecided |
| `GCC_NEW` | Commented-out platform allocation hook; inactive |
| `TARGET_OS_IPHONE`, `TARGET_IPHONE_SIMULATOR`, `TARGET_OS_UNIX` | Legacy platform conditionals, outside supported desktop presets |
| `CMATH_N` | `math/Random.h` only undefines it |

## Third-party/generated defines

| Define | Owner and behavior |
|---|---|
| `TRACY_ENABLE` | Supplied by `Tracy::TracyClient` when linked |
| `TRACY_OPENGL_DISABLE` | Tracy disables GPU zones on Apple; ember avoids that header there |
| `TRACY_ON_DEMAND`, `TRACY_NO_CRASH_HANDLER` | vcpkg port features; ember requests neither; documented default includes crash handling and collects from startup |
| `LOGURU_WITH_STREAMS=0`, `LOGURU_USE_FMTLIB=0` | loguru target selects printf logging |
| `SOL_*`, `EASTL_*`, `LUA_*` | Library defaults; no custom settings here (EASTL allocation hooks are separate) |
| `GLFW_*` | Window constants; glad precedes GLFW instead of using `GLFW_INCLUDE_NONE` |
| `CMAKE_INTDIR` | Multi-config generator's configuration name |
| `VCPKG_ROOT` | Environment path, not a preprocessor define; read by presets/toolchain fallback |

Whether to remove `RELEASE` and the legacy GL/platform helpers remains undecided. Other cleanup candidates: [notes](../notes/2026-12-12-defunct-code-review.md).
