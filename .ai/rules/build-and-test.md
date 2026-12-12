# Build and test

Only document or run what exists. Mark anything not yet present as **upcoming**.

## Current build (premake5 + cmake, Xcode or Visual Studio)
Tools: `premake5` (project generation), `cmake` (third-party libs), Xcode on macOS, VS 2017 on Windows. Submodules must be cloned: `git submodule update --init --recursive`.

| Step | macOS | Windows |
|---|---|---|
| Build third-party libs | `. build_scripts/build_dependancies.sh` (runs `premake5 build_thirdparty` in `projects/`) | `build_scripts\build_dependancies.bat` |
| Generate project | `. build_scripts/regen_project.sh` (`premake5 xcode4`) | `build_scripts\regen_project.bat` (`premake5 vs2017`) |
| Build | Open `projects/generated_project/` in Xcode | Open the VS solution in `projects\generated_project\` |
| Clean third-party | `build_scripts/clean_dependancies.sh` (`premake5 clean_thirdparty`) | |

- `projects/premake5.lua` defines workspace `ember-engine` (Debug and Release) with projects `flextGL` (C lib), `Remotery` (C lib), `ember` (C++14 static lib) and `ember-test` (console app that links everything).
- `projects/thirdparty.lua` defines the `build_thirdparty` and `clean_thirdparty` actions and the options (`EASTL.Config`, `string_id.Config`, `sol2.Config` lua or luajit, `Remotery.Enabled`, `Remotery.API`). Each lib has its own script in `projects/thirdparty_build_scripts/*.lua`. They install headers and libs into `include/` and `lib/` at the repo root and write `projects/thirdparty_build_flags.lua`, which `premake5.lua` loads.
- Output: libs to `lib/`, executables to `bin/`.
- Only macOS and Windows are accepted by `check_platform_supported()`. Linux is not supported.

### Agent notes
- The tools above (`premake5`, `cmake`, `clang-format`) may be missing on the machine. Check with `which` before running, and report what you could not verify instead of guessing.
- A build needs Xcode or VS and writes lots of files. Don't run it unless asked or clearly needed to verify your change.

## Tests
There is no automated test suite today. `src/ember-test/main.cpp` is a manual demo. Don't claim tests pass. **Upcoming:** a real unit test setup (UnitTest++ is on the TODO list of libs to research).

## Formatting
`.editorconfig` (tabs, LF, trimmed whitespace) and `.clang-format` (Allman, tabs, padded parentheses, right-aligned pointers) define the style. CLion reads both. They replace the old astyle setup (`build_scripts/astyle.conf` and `code_styler.sh` were removed). `clang-format` may not be installed, so check with `which clang-format`. Format only the files you change (`clang-format -i <file>`) and don't reformat the repo or `src/thirdparty/`. `.clang-format` has not been validated against the existing code, so review the diff of any formatted file. **Never format anything under `src/thirdparty/`.** It is guarded by `src/thirdparty/.clang-format` (`DisableFormat: true`), `.clang-format-ignore`, and `.editorconfig` (settings unset there), but an editor "reformat" command can still bypass these, so don't run one on a thirdparty file. See `code-style.md`.

## Upcoming: CLion and CMake migration (not done)
The maintainer plans to move to a CLion-friendly build (CMake). Until a thread lands it:
- Treat the premake5 setup above as the source of truth.
- Don't add `CMakeLists.txt` or remove premake files unless asked.
- When it lands, update this file in the same change, and note it in `notes/DONE.md`.
