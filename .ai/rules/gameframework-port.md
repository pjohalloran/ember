# Porting from gameframework

`gameframework` is the older engine (premake4, OpenGL 3.3, LuaPlus, Bullet, OpenAL, exceptions, STL). It lives in a sibling checkout (for example `~/work/github/personal/gameframework`). **Read it for reference. Never modify it.**

Modules there: `3rdParty, GLSLCompiler, Pool3d, TestApp, build, datastructures, eventmanager, exceptions, fileio, gamebase, graphics, gui, input, logging, logic, math, memory, physics, resourcecache, scripting, sound, timer, unittests, views`.

## Status
Already brought over (see `notes/DONE.md`): premake scripts, parts of gamebase, math. Decided not to bring: datastructures (EASTL replaces it). Candidates to rethink, from `notes/TODO.md`: eventmanager, scripting, resourcecache, graphics, shaders, physics, sound, memory, parts of fileio.

## How to port
1. Ask the maintainer which module is next, or follow `notes/TODO.md`.
2. Read the old code, then **rewrite** it in ember's style (`code-style.md`). Don't copy-paste: drop exceptions, deep hierarchies, boost and STL containers where EASTL fits, and old platform macros.
3. Keep the data-oriented goal in mind. Prefer plain structs and arrays.
4. Put code in the matching `src/<area>/` folder and namespace. Add a header comment with file name, author (copied from a neighbouring file) and a date.
5. Update `notes/TODO.md` and `notes/DONE.md`.
