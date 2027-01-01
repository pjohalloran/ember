# Cleanup candidates (reviewed 2026-12-12)

Optional to-do pool, not rules or confirmed defects. The original review was read-only, with no build. Recheck users/platform behavior before removing anything; delete resolved entries.

## Code to investigate

- `core/EmberPlatform.h`: unused `mmioFOURCC`, `STRCPY`, `GLFW_FUNC_PRE`; inactive iOS/OpenGLES/`TARGET_OS_UNIX` branches; commented `GCC_NEW`; possibly unused Windows headers (`mmsystem.h`, `direct.h`, `crtdbg.h`). Consider consolidating platform branches, with Windows verification.
- `core/Ember.h`/`.cpp`: `NonCopyable` and legacy `GF_*`/GL-error helpers have no outside users found. Check unused includes and commented boost code. `Delete`/`DeleteArray` use legacy `throw()`/`NULL`, and null only a local pointer copy; callers are in `EmberApp.cpp`.
- `math/EmberMath.h`: unused umbrella header. `ICleanable`/`ICleanableObserver`: only reference each other.
- `core/EmberTypes.h`: commented `DWORD`/`WORD`; `WindowSystem.cpp`: commented fullscreen creation; other stray `};`/`NULL` occurrences.
- `ScriptingSystem.cpp`: null check after throwing `new`; early failure paths use `printf`.
- `RELEASE` has no readers. Matrix4 retains two inverse implementations; the optional Cramer version is now exercised by CI, so it is not dead code.
- `.gitignore`: reassess legacy entries such as `*.a` before removing them.

## Documentation follow-up

README's Windows/Linux "not tested" wording predates CI verification. Distinguish CI builds/tests from untested interactive demos; current recorded status is in [build-and-test.md](../rules/build-and-test.md#verification).
