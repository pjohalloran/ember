# C/C++ style

Match the surrounding code and format only task files. `.clang-format` and `.editorconfig` define formatting; the conventions below guide new code where older code differs. Final C/C++ or CMake verification remains `style-changes`, then `run-unit-tests` as required by `AGENTS.md`.

## Language and data

- C++20; no C++23 features. Prefer a simple subset; don't add coroutines, concepts or ranges unless asked.
- No exceptions or RTTI: no `throw`, `try`, `catch`, `dynamic_cast` or `typeid`. CMake currently does not enforce this with compiler flags. Use `noexcept`, not legacy `throw()`.
- Desktop platform branches use `_WINDOWS`/`TARGET_OS_MAC`/`__linux__` in `core/EmberPlatform.h`. Verification status: [build-and-test.md](build-and-test.md#verification).
- Prefer plain structs, arrays and shallow hierarchies. Keep small fixed-size data off the heap.
- Use `core/EmberTypes.h`'s `I8 U8 I16 U16 I32 U32 I64 U64 F32 F64`. Use `int`/`char **` only where standard signatures such as `main` require them.
- `I64`/`U64` must remain `long long`/`unsigned long long`; `long` truncates on Windows. Print with `%lld`/`%llu`; ask before changing these types.
- Prefer `nullptr`, `bool`, `constexpr` constants, hashed `StringHash`/`"text"_id` strings and avoiding runtime paths. Use `std::filesystem` error-code overloads.
- Use `auto` only for long standard-library types. Lambdas are allowed.

## Formatting

- Allman braces, tabs (width 4), LF endings. Indent namespaces, classes, cases and preprocessor blocks. Access specifiers are indented one level; members one further, with a blank line after the specifier.
- Pointers/references hug names: `AbstractSystem *system`, `const Event &event`.
- Pad parentheses, not subscripts: `if ( x != nullptr )`, `sizeof( F32 )`, `_systems[i]`. Put spaces around operators.
- Keep blank lines around blocks; don't churn legacy whitespace-only blank lines or unrelated four-space indentation. New code uses tabs.
- Use the formatter through [style-changes](../skills/style-changes/SKILL.md), review its diff and restore unrelated formatting. Older code may not match the configuration.

## Naming

| Kind | Convention |
|---|---|
| Types/files | `PascalCase`, matching `.h`/`.cpp`; `ember_eastl_memory.cpp` is an existing exception |
| Interfaces/abstract bases | `IKeyboardListener`, `AbstractSystem` |
| Functions/methods | `PascalCase`; virtual callbacks use `V`, e.g. `VInitialize`; `override` is allowed |
| Private/protected members | `_camelCase` |
| Locals/parameters | `camelCase` |
| Public data fields | Usually `PascalCase`; preserve surrounding exceptions such as variant fields |
| Constants | `PascalCase`; reserve `ALL_CAPS` for macros |
| System name | `static const char *Name` |
| Namespaces | Lowercase under `ember::`, matching folders; nested blocks rather than `a::b` syntax |

## Headers and classes

- New headers use `#pragma once` plus the established `__EMBER_<NAME>_H` guard. The reserved double-underscore form is legacy style; preserve it.
- File header: `/* ... */` with `@file`, `@author` copied from a neighboring file, and `@date dd/mm/yyyy`.
- Include standard/third-party headers first, then project headers rooted at `src/`. `core/Ember.h` supplies common engine declarations. Forward-declare in headers where practical.
- No new global/header-scope `using namespace` outside the engine namespace. The existing global `ember::core::literals` import is intentional.
- Class order: private, protected, public; data before methods. Inline short accessors; mark read-only accessors `const`.
- Single-argument constructors and default math constructors use `explicit`. Initialize every member in declaration order. Don't copy initializer-list backslashes or stray semicolons after function bodies.
- Systems derive from `AbstractSystem`; types with virtual methods need virtual destructors.

## Ownership and errors

- Prefer EASTL containers for new engine code; don't introduce new `std::` containers. Existing standard-library strings, time, threading and random facilities remain in use.
- Owners use explicit raw pointers: allocate with `new`, delete in the owner, null afterward. Non-owning pointers are raw. No `shared_ptr`; ask before introducing `unique_ptr`.
- Keep EASTL `operator new[]` hooks in `core/ember_eastl_memory.cpp` in sync with allocation changes. Custom memory systems are upcoming.
- Read-only objects use `const T &`; out parameters use `T &`.
- Return `bool`/`TryGet...` for recoverable failures. Log through printf-style `LOG_F` and debug-only `DLOG_F`.
- `DCHECK_*_F` is debug-only. Release bounds/safety must be enforced at runtime; use `CHECK_*_F` only where failure must abort.
- New systems log initialization/shutdown, warn on repeated calls and return true for those repeated calls.

## Comments

Describe intent; keep existing TODOs, but add no large commented-out code blocks. Use Doxygen comments for public math/core APIs; optional for systems. Existing section dividers use `//` blocks.
