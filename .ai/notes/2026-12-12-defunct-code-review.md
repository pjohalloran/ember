# Defunct code review (2026-12-12)

A read-only review for leftovers from the old build and code. It is a **to-do pool to come back to**, not a list of defects. Many items will resolve themselves as the project develops (the gameframework port, Windows and Linux testing). Nothing here has been fixed yet. Findings come from grep and reading the CMake files; no build was run. When an item is fixed, delete it from this file.

## Certainly dead
1. `src/core/EmberPlatform.h`:
   - `mmioFOURCC`, the `STRCPY` macros and `GLFW_FUNC_PRE` have no users.
   - The iOS/OpenGLES and `TARGET_OS_UNIX` branches cannot be reached (desktop only).
   - The commented `GCC_NEW` lines are dead.
   - The Windows includes `<mmsystem.h>`, `<direct.h>` and `<crtdbg.h>` are probably unused (check on Windows).
   - Action: delete these and collapse the three near-identical platform blocks into one.
2. `src/core/Ember.h`:
   - `NonCopyable`, `GF_CHECK_GL_ERROR*`, `GF_CLEAR_GL_ERROR`, `GfCheckGlError*` and `GetOpenGLError` have no users outside `Ember.h`/`Ember.cpp` (the `GF_` prefix comes from gameframework).
   - `Delete` and `DeleteArray` are used only by `EmberApp.cpp`. They still use `throw()` and `NULL`, and nulling the local pointer copy does nothing. Switch them to `noexcept`.
   - The commented boost `SortBy_SharedPtr_Content` and the boost TODO include are dead.
   - `<memory>`, `<new>`, `<cstring>`, `<cstdio>` and `<cstdlib>` look unused.
3. `src/core/EmberEndianConv.h` is included by nothing. It also has a precedence bug (`value & 0x00FF << 8` should be `( value & 0x00FF ) << 8`). Delete it, or fix it when needed.
4. `src/math/EmberMath.h` (umbrella header) is included by nothing.
5. `src/core/ICleanable.h` and `ICleanableObserver.h` are used only by each other.
6. `src/core/EmberTypes.h` lines 28 to 42: commented-out `DWORD`/`WORD` block.
7. `EMBER_MATRIX_USE_CRAMER_INVERSE` (`math/EmberMathDefines.h`, `math/Matrix4.cpp`) is never enabled. Pick one inverse implementation.
8. The `RELEASE` define (`CMakeLists.txt` and `src/CMakeLists.txt`) is never read; only `DEBUG` is.
9. `src/app/WindowSystem.cpp` has a commented-out fullscreen `glfwCreateWindow` line.

## Probably dead or broken
12. `ScriptingSystem.cpp`: `new sol::state()` followed by a null check is dead (`new` throws). Failure paths use `printf` instead of `LOG_F`.
13. `NULL` remains in `EmberApp.cpp` and `WindowSystem.cpp`. Use `nullptr`.
14. Stray `};` after in-class function bodies (`Ember.h`, `ScriptingSystem.h`).
15. `math/Random.cpp` uses `std::bind` and reseeds on every call (low priority; also see the `ValueF32` range issue in `roadmap.md`).
16. `.gitignore` has Premake-era entries: `/include`, `/lib`, `/obj`, `/bin`, `*.sln`, `*.suo`, `*.sdf`, `*.a`. Check `.codex/` and `cmake-build-debug/` handling too.

## Docs worth a look
22. Keep the "Linux not supported" wording in old docs consistent with the Linux branch now in `EmberPlatform.h` (still untested).
23. The `scripts/windows/*.bat` files and the Windows branches are untested. They are not dead, but they are the likeliest place for stale code.
