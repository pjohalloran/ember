---
name: style-changes
description: Formats the C/C++ files changed in the working tree with the project's .clang-format, never touching src/thirdparty. Use after finishing any code change, or when asked to style or format changed code.
---

# Style changed code

Format only the C/C++ files you changed, using the repo's `.clang-format` and `.editorconfig`.

## 1. Find the changed files
Read-only git is fine without asking:
```sh
git diff --name-only HEAD
git diff --name-only --cached
git ls-files --others --exclude-standard
```
Combine the lists and keep only files ending in `.h`, `.hpp`, `.c`, `.cpp`, `.mm`. Drop:
- anything under `src/thirdparty/` (never format it),
- `src/flextGL/` (generated),
- files you did not change in this task (for example a pre-existing local edit by the maintainer). If unsure whether a changed file is yours, ask before formatting it.

If nothing is left, report "no C/C++ changes to style" and stop.

## 2. Format
Prefer the CLion MCP `reformat_file` tool for each file when CLion is connected (it uses `.clang-format`). Otherwise, if `clang-format` is installed (`which clang-format`):
```sh
clang-format -i <file> [<file> ...]
```
If neither is available, say so in your report and do not hand-format.

## 3. Check
- Run `git diff` on each formatted file. The diff should only touch lines you changed or that sit right next to them. If the formatter rewrote large unrelated parts of a file, undo that formatting (restore only those hunks, keeping your own change) and report that `.clang-format` does not match the file's existing style.
- Confirm nothing under `src/thirdparty/` is modified: `git status --short src/thirdparty`.
- Do not stage or commit. Leave the edits in the working tree unless asked.

## 4. Report
List the files formatted, and any file skipped and why.
