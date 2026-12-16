# Porting from gameframework

`gameframework` is the older engine (premake4, OpenGL 3.3, LuaPlus, Bullet, OpenAL, exceptions, STL). It lives in a sibling checkout (for example `~/work/github/personal/gameframework`). **Read it for reference. Never modify it.**

Modules there: `3rdParty, GLSLCompiler, Pool3d, TestApp, build, datastructures, eventmanager, exceptions, fileio, gamebase, graphics, gui, input, logging, logic, math, memory, physics, resourcecache, scripting, sound, timer, unittests, views`.

## Status
Already brought over (see `roadmap.md`): parts of gamebase, math. Decided not to bring: datastructures (EASTL replaces it). Candidates to rethink, from `roadmap.md`: eventmanager, scripting, resourcecache, graphics, shaders, physics, sound, memory, parts of fileio.

## How to port
1. Ask the maintainer which module is next, or follow `roadmap.md`.
2. Read the old code, then **rewrite** it in ember's style (`code-style.md`). Don't copy-paste: drop exceptions, deep hierarchies, boost and STL containers where EASTL fits, and old platform macros.
3. Keep the data-oriented goal in mind. Prefer plain structs and arrays.
4. Put code in the matching `src/<area>/` folder and namespace. Add a header comment with file name, author (copied from a neighbouring file) and a date.
5. Update `roadmap.md`.

## Porting the unit tests
gameframework's tests are CxxTest suites in `src/unittests/` (17 `*TestSuite.h` files, about 244 `test*` methods, and `testdata/`). ember uses Catch2 (see `build-and-test.md`). Per suite:
- Math (Vector3, Vector4, Point, Point3, Matrix4, Frustrum, Circle): port to `src/math/tests/<Type>Tests.cpp`, one `TEST_CASE` per old `test*` method or group, tagged `[math]`. Keep the numbers and expected values, drop the class boilerplate, and use `F32`.
- DynamicArray, LinkedList, Queue, Stack: not ported (datastructures are replaced by EASTL).
- GameLog, GameOptions, GameException, GameMain, SystemCheck: only when the ember equivalent exists (no exceptions in ember).
- StackAllocator: when the memory system is ported.
Read the old test, check what it asserts against ember's current behaviour, and report any real mismatch instead of loosening the test. Done so far (78 test cases): StringHash, EmberVariant, EmberTimer, Event, FileSystem, Vector3, Vector4, Point2, Point3, Matrix4 (both inverses: CI also runs one job with `EMBER_MATRIX_USE_CRAMER_INVERSE=ON`), Plane, Random. Also `Frustrum` and `BoundingSphere`. gameframework's Frustrum tests were mostly empty stubs, so these are new. Not ported: Circle (no ember type), and the fine-grained per-operator cases of the old suites, which were merged into fewer test cases.
