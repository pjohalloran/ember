---
name: style-changes
description: Format C/C++ files changed by the current task. Run after C/C++ edits or when formatting is requested, before run-unit-tests.
---

# Style changes

1. Combine `git diff --name-only HEAD`, `git diff --name-only --cached` and `git ls-files --others --exclude-standard`. Keep existing task-owned `.h`, `.hpp`, `.c`, `.cpp`, `.mm` files; exclude `build/` and unrelated user edits. Ask if ownership is unclear. If empty, report "no C/C++ changes to style" and stop.
2. Prefer CLion `reformat_file` with the repo's `.clang-format`/`.editorconfig`. Otherwise check `which clang-format` and use `clang-format -i` on that file list. If neither is available, report it; don't hand-format.
3. Review each formatting diff. Restore only unrelated formatting hunks while retaining task edits; report any configuration mismatch.
4. List formatted/skipped files and reasons. Leave edits unstaged and uncommitted unless explicitly asked otherwise. Then run [run-unit-tests](../run-unit-tests/SKILL.md), as required by [AGENTS.md](../../../AGENTS.md).
