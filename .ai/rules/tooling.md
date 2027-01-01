# Searching and editing

Prefer CLion MCP (`mcp__clion__*`) while CLion has this project open. If unavailable, use built-in file tools and `rg`/`git`, and report the fallback. Exclude generated `build/` content from searches.

| Need | CLion tool | Fallback |
|---|---|---|
| Symbol | `search_symbol` | `rg -n` in `src/` |
| Text/pattern | `search_text` / `search_regex` | `rg -n` |
| Filename/tree | `search_file` / `list_directory_tree` | `rg --files` / `find` |
| Read | `read_file` | Built-in file reader |

- Read before editing; use small patches matching the surrounding style.
- For renames/signature changes, find symbols and all users; confirm with text search for macros and non-C++ files. Update every caller.
- Run `get_file_problems` on each changed C/C++ file when CLion is available; fix introduced problems. Format with `reformat_file` through [style-changes](../skills/style-changes/SKILL.md).
- Added/removed/moved source files require the area's explicit CMake source list to change and a new configure; see [build-and-test.md](build-and-test.md).
- Don't change IDE/toolchain settings unless asked. Use `load_cmake` only after build-file changes. Use terminal builds; CLion run configurations/terminal need a request or a clear verification need.
- CLion Git/changelist tools follow [git-and-safety.md](git-and-safety.md).
