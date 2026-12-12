# Tooling: searching and modifying code

Prefer the CLion MCP server (tools named `mcp__clion__*`) when it is connected. It works only while CLion is running with this project open. If it is not available, fall back to the agent's built-in file tools and `rg`/`git`, and say so in your report.

## Searching
| Need | Prefer | Fallback |
|---|---|---|
| Find a class, function or other symbol | `search_symbol` | `rg -n "\bName\b" src --glob '!src/thirdparty/**'` |
| Find text | `search_text` | `rg -n` |
| Find a pattern | `search_regex` | `rg -n` |
| Find a file by name | `search_file` | `rg --files` / `find` |
| See the tree | `list_directory_tree` | `ls`, `find` |
| Read a file | `read_file` | built-in read tool |

- Exclude `src/thirdparty/` from searches unless you are specifically looking at a library's API. Treat what you find there as read-only reference.
- Symbol search understands C++ scopes better than text search, so use it to find definitions, overrides (`V*` methods) and users before changing a signature. Confirm with a text search, since macros and `.lua` build files are not symbols.

## Modifying
- Make small, targeted edits (`apply_patch` or the built-in edit tool). Read the file first and match its style.
- After editing C/C++ files, run `get_file_problems` on each changed file when CLion is available, and fix problems you introduced.
- Format only the files you changed, with `reformat_file` (CLion, uses `.clang-format` and `.editorconfig`) or `clang-format -i` as a fallback. Never format `src/thirdparty/`, and don't reformat a whole file just to make a small edit if the formatter would churn unrelated lines. Check `git diff` afterwards.
- Renames and signature changes: search for all users first (symbol and text), update every one, and re-run `get_file_problems`. If files are added, removed or moved, update that folder's `CMakeLists.txt` (source lists are explicit) and re-run `cmake --preset`.
- CLion opens the `CMakePresets.json` presets (use `macos-ninja` or `linux-ninja`). Don't change CLion or toolchain settings unless asked, and run `load_cmake` only when the build files changed.
- Don't use CLion's terminal or run configurations to build or run things unless asked or clearly needed to verify your change. Report what you ran.
- Git stays under `git-and-safety.md`. CLion's changelist and git tools follow the same rules: read-only is fine, anything that writes only when explicitly requested.
