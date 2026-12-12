# C/C++ code style

Each rule is tagged with where it comes from:
- **[format]** enforced by `.clang-format` / `.editorconfig` (these replaced the old `astyle.conf`; the rules came from it)
- **[TODO]** stated in `roadmap.md` (the former TODO notes) or the README
- **[build]** set by the CMake files
- **[inferred]** the maintainer's habit, seen consistently in `src/`
- **[mixed]** the code is inconsistent; the rule says what to do in new code

Match the file you are editing. Don't reformat code you aren't changing.

## After every change
Run the `style-changes` skill (`.ai/skills/style-changes/SKILL.md`) after any change that touches C/C++ files. It formats only your changed files and never touches `src/thirdparty/`.

## Language and platform
- C++20 **[build]** (`CMAKE_CXX_STANDARD 20` in the top-level `CMakeLists.txt`). Don't use C++23 or later features. Prefer the simple subset: no coroutines, concepts or ranges unless asked. Use `std::filesystem` with the `std::error_code` overloads (no throwing overloads).
- No exceptions **[TODO]**, and no RTTI **[TODO]**: don't use `throw`, `try`, `catch`, `dynamic_cast` or `typeid` in new code. Note: the build files don't pass `-fno-exceptions` or `-fno-rtti` today, so nothing enforces this.
- Desktop only: macOS, Windows and Linux **[TODO]**. Platform code goes behind `_WINDOWS` / `TARGET_OS_MAC` / `__linux__` **[build]**, mostly in `core/EmberPlatform.h`. The Linux branch is untested.
- Simplicity and data-oriented design **[TODO]**: plain structs and arrays over deep class hierarchies; few classes.

## Formatting
- Allman braces: opening brace on its own line **[format]**. Even `namespace` braces and one-line bodies get their own lines.
- Indent with tabs **[format]**. Namespaces, classes, switch, case and preprocessor blocks are all indented **[format]**. Access specifiers (`private:`, `public:`) are indented one level inside the class, and members one more, with a blank line after the specifier **[inferred]**.
- Pointer and reference sign hug the name: `AbstractSystem *a`, `const Event &rhs`, `char **argv` **[format]**.
- Spaces inside parentheses and around operators: `if ( x != nullptr && y )`, `for ( U32 i = 0; i < n; ++i )` **[format]**. Index brackets are not padded: `_systems[i]` **[inferred]**. `sizeof( F32 )` is padded **[inferred]**.
- Blank lines around blocks, and blank lines keep the indent whitespace **[format]** (old astyle behaviour: empty lines inside functions may contain tabs; `.clang-format` does not reproduce this, so don't churn those lines).
- Linux (`\n`) line endings **[format]**.
- Format with `clang-format -i` (check `which clang-format`, it may not be installed) or the CLion formatter on the files you change, rather than by hand. `.clang-format` has not been validated against the existing code, so review the diff of any formatted file. Never format `src/thirdparty/`: it is guarded by `src/thirdparty/.clang-format`, `.clang-format-ignore` and `.editorconfig`, but an editor "reformat" command can bypass them.
- **[mixed]** A few files use 4 spaces (`EmberApp.h`, `FileSystem.h`). Don't copy that; new code uses tabs.

## Naming
- Types (classes, structs): `PascalCase`: `EmberApp`, `Vector3`, `EventSystem` **[inferred]**. Many are prefixed `Ember` in `core/` (`EmberVariant`, `EmberTimer`), but the prefix isn't required elsewhere.
- Interfaces: `I` prefix: `ICleanable`, `IKeyboardListener`. Abstract bases use `Abstract`: `AbstractSystem` **[inferred]**.
- Methods and free functions: `PascalCase`: `Initialize()`, `GetInitPriority()`, `Hash()` **[inferred]**.
- Virtual methods: `V` prefix: `VInitialize`, `VUpdate`, `VShutdown`, `VGetSystemName` **[inferred]**. Overrides repeat `virtual`; the `override` keyword is not used (but is allowed in new code).
- Private and protected data members: `_camelCase`: `_systems`, `_exePath`, `_initialized` **[inferred]**.
- Locals and parameters: `camelCase` **[inferred]**.
- Plain-struct public fields: `PascalCase` (`Event::Id`, `ArgCount`, `Data`) **[inferred]**; `EmberVariant` fields are `camelCase` (`asBool`, `handle`). New plain-data structs: follow the surrounding struct.
- Constants: `static constexpr U32 MaxArgs = 8;` in `PascalCase`, not `ALL_CAPS` **[inferred]**. `ALL_CAPS` is for macros only.
- Static class strings: `static const char *Name;` per system **[inferred]**.
- Namespaces: lowercase, mirroring the folder, all under `ember::`: `ember::core`, `ember::math` **[inferred]**. Nested namespaces are written one inside the other, not as `a::b {}` **[inferred]**.
- Files: `PascalCase.h` / `.cpp`, one main type per file, named after the type (`Vector3.h`). `ember_eastl_memory.cpp` is an exception. Headers use `.h`, never `.hpp`.

## Types
- Use ember's typedefs from `core/EmberTypes.h`: `I8 U8 I16 U16 I32 U32 I64 U64 F32 F64` **[inferred]**. Use `int` and `char **` only where a standard signature needs them (`main`, `argc`, `argv`).
- **[mixed]** `I64` and `U64` are typedef'd as `long` / `unsigned long`, which is 32 bit on Windows. Don't rely on their width on Windows, and don't change them without asking.
- Use `nullptr` in new code **[inferred]**; the code has a few older `NULL` uses (`EmberApp.cpp`, `Ember.h`). Prefer `bool` over `int` flags.

## Headers and includes
- Header guard: `#pragma once` first, then the classic guard `#ifndef __EMBER_<NAME>_H` / `#define` / `#endif` **[inferred]**. Both are used together in almost every header. Use that pair in new headers. (The double-underscore prefix is technically a reserved identifier; it is the established style, so keep it.) `FileSystem.h` has only the classic guard.
- Every file starts with a comment block: `@file`, `@author <name>` (copy it from a neighbouring file), `@date dd/mm/yyyy`, optionally a one-line description **[inferred]**.
- Include order: standard and third-party `<...>` includes first, then project includes in quotes, rooted at `src/`: `#include "core/Ember.h"` **[inferred]**. Project headers include `core/Ember.h` (pulls in loguru, types, platform) rather than each piece.
- Forward declare in headers where possible, and include in the `.cpp` **[inferred]** (see `EmberApp.h`).
- **[mixed]** `using namespace ember::core;` inside the `ember` sub-namespaces is common (42 places) and `EmberStringHash.h` puts `using namespace foonathan::string_id::literals;` at global scope on purpose so `"x"_id` works everywhere. Never put new `using namespace` at global scope or in a header outside a namespace, other than that existing literal.

## Classes
- Layout: `private`, then `protected`, then `public` **[inferred]**. Data members first, then methods. Short accessors are defined inline in the class body (multi-line, Allman), usually marked `inline` and `const` **[inferred]**.
- Systems derive from `AbstractSystem`; virtual destructor on any class with virtual methods **[inferred]**.
- Constructors that take one argument, or no arguments in the math types, are `explicit` **[inferred]** (`explicit inline Vector3()`).
- Initialiser lists on every member, in declaration order. A backslash continuation per line appears in `EmberApp.cpp`; it is unnecessary, don't copy it.
- Stray `;` after in-class function bodies (`};`) appears in places. Don't add it.
- Event data and math types are plain data with `memset`/`memcpy` and fixed-size arrays (`Data[MaxArgs]`, `_vec[3]`) **[inferred]**; this fits the data-oriented goal. Don't use heap allocation for small fixed-size data.

## Memory and ownership
- Containers: `eastl::` (`eastl::vector`, `eastl::hash_map`, `eastl::sort`) in engine code **[TODO]** **[inferred]**. `std::string` and `std::chrono`/`std::thread`/`std::mt19937` are still used (`Ember.h`, `Random`, `EmberApp`); for new containers prefer EASTL, and don't introduce new `std::` containers.
- EASTL needs `operator new[]` hooks, defined in `core/ember_eastl_memory.cpp` (plain `malloc`, ignores the name and flags). Keep them in sync if you change allocation.
- Ownership is explicit and manual **[inferred]**: owners hold raw pointers, `new` in the constructor, `delete` in the destructor, then set to `nullptr`. Helpers `Delete()` and `DeleteArray()` live in `core/Ember.h`. Non-owning pointers are plain raw pointers. Smart pointers are not used today (a `boost::shared_ptr` is commented out). Don't add `shared_ptr`; ask the maintainer before introducing `unique_ptr`.
- Pass by `const T &` for read-only inputs and `T &` for out parameters (`TryGet( hash, EmberVariant &data )`) **[inferred]**.
- Custom allocators and a memory system are future work (ported from gameframework's `memory`, see `gameframework-port.md`).

## Error handling and logging
- No exceptions. Return `bool` for success/failure from `VInitialize` / `VShutdown`; use `TryGet...` methods returning `bool` with an out parameter **[inferred]**.
- Logging uses loguru **[inferred]**: `LOG_F( INFO|WARNING|ERROR, "fmt %s", ... )`, and `DLOG_F` for debug-only. Format with printf-style strings.
- Preconditions and bounds use loguru checks: `DCHECK_NOTNULL_F`, `DCHECK_GE_F`, `DCHECK_LT_F` (debug-only) **[inferred]**. Use `CHECK_*_F` only for conditions that must hold in release.
- Each system logs `"<Name> initialized"`, warns on double initialise/shutdown, and returns `true` in that case **[inferred]**; follow that pattern for a new system.
- **[mixed]** `core/EmberStringHash.cpp` has a `try`/`catch`/`throw` for a string_id hash collision (only when `STRING_HASH_DATABASE_ON` is defined). Also `Delete`/`DeleteArray` in `core/Ember.h` use the removed `throw()` specifier (use `noexcept` in new code). Don't copy either. When you touch these, replace them: `noexcept`, and a `DCHECK`/`LOG_F` instead of rethrow, but ask the maintainer first about the collision handling.

## Comments
- Describe intent. Section dividers are `//` blocks (`// EmberApp` between `//` lines) **[inferred]**.
- Doxygen-style `/** ... */` with `@param` and `@return` is used for math functions (`Point3.h`, `Matrix4.h`). Use it for public APIs of new math or core types; it's optional for systems **[mixed]**.
- File headers use `/* ... */`. Notes to self are `// TODO ...` (9 in `src/`). Keep them, and don't leave large commented-out code in new work **[mixed]**: `Ember.h` and `EmberTypes.h` carry old commented blocks waiting for the gameframework port.

## Other
- Prefer `constexpr` over `#define` for constants; `static constexpr U32 MaxArgs = 8;` **[inferred]**.
- Use `auto` only for long standard-library types (`std::chrono` results) **[inferred]**.
- Lambdas are allowed but rare (`LoggingSystem.cpp`).
- Strings in the engine: prefer hashed `StringHash` / `"text"_id` over runtime strings **[TODO]**.
- Avoid paths at runtime where possible **[TODO]**.
