---
name: run-unit-tests
description: Builds ember and runs its unit tests (Catch2 through CTest), and reports how many passed. Use at the end of any change that touches C/C++ or CMake files, after the style-changes skill, or when asked to run the tests.
---

# Run the unit tests

Details of the test setup are in `.ai/rules/build-and-test.md` (Tests). This skill is the checklist.

## 1. Pick the preset
`macos-ninja` on macOS, `linux-ninja` on Linux, `windows-vs` on Windows. Check `which cmake ctest` first; if one is missing, say so and stop. `VCPKG_ROOT` must be set (the scripts fall back to `~/vcpkg`).

## 2. Debug
```sh
scripts/unix/test.sh                 # builds, then runs ctest (Debug)
# or, after configuring: cmake --build --preset <preset>-debug && ctest --preset <preset>-debug
```
On Windows use `scripts\windows\test.bat` (**untested**). To run part of the suite: `scripts/unix/test.sh <preset> debug -R <name>`.

## 3. Release
Also run `scripts/unix/test.sh <preset> release` when the change could behave differently in Release (math, hashing, `DEBUG`-only checks, `#if` blocks), or when asked. Otherwise Debug is enough.

## 4. If a test fails
Read the Catch2 output (`ctest` prints it on failure). Fix the cause in the code, or fix the test only when the test is wrong; never loosen or delete a test to get green. Tests marked `[!shouldfail]` are known issues listed in `roadmap.md`: they pass while the bug exists and fail once it is fixed, which means the marker should then be removed.

## 5. Report
Say which preset and configuration you ran, how many tests passed out of how many, and any failure. Say plainly what you could not run (for example Windows, Linux, or the sanitizer presets when working on macOS). Do not stage or commit.
