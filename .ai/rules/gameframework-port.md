# Porting from gameframework

The sibling `gameframework` checkout is reference-only: **never modify it**. Its old stack includes premake4, OpenGL 3.3, LuaPlus, Bullet, OpenAL, exceptions and STL.

Follow [roadmap.md](roadmap.md) for scope/status, or ask which module is next when unspecified. Rewrite in [ember's style](code-style.md): remove exceptions, deep hierarchies, boost and old platform macros; replace STL containers with EASTL where appropriate. Prefer plain structs/arrays, use matching `src/<area>/` namespaces, add file headers, register sources/tests in CMake and update the roadmap.

## Tests

Old tests live in `gameframework/src/unittests/` as CxxTest suites. Read each assertion against current ember behavior; report mismatches rather than loosening expectations.

| Old suite | Destination/decision |
|---|---|
| Vector3/4, Point/Point3, Matrix4, Frustrum, Circle | Catch2 `src/math/tests/<Type>Tests.cpp`, tagged `[math]`; preserve values, use `F32`, remove class boilerplate |
| DynamicArray, LinkedList, Queue, Stack | Not ported; EASTL replaces them |
| GameLog, GameOptions, GameException, GameMain, SystemCheck | Only when an ember equivalent exists; no exception types |
| StackAllocator | When memory is ported |

Circle has no ember type yet. Fine-grained operator tests were grouped into fewer cases; old Frustrum tests were mostly stubs. Test registration: [build-and-test.md](build-and-test.md#tests).
