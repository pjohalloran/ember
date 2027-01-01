---
name: run-unit-tests
description: Build ember and run Catch2 through CTest. Use after C/C++ or CMake changes following style-changes, or when tests are requested.
---

# Run unit tests

1. Check `which cmake ctest`; report missing tools and stop if unavailable. Pick `macos-ninja`, `linux-ninja` or `windows-vs` for the host. Scripts use `VCPKG_ROOT`, falling back to `~/vcpkg`.
2. Run `scripts/unix/test.sh <preset> debug` (Windows: `scripts\windows\test.bat`, untested). This builds before CTest; extra arguments filter tests, e.g. `-R Vector3`.
3. Also run Release when requested or behavior may differ there: math, hashing, debug-only checks or conditional compilation. Use `scripts/unix/test.sh <preset> release`.
4. Investigate failures. Fix code, or tests only when their expectations are wrong; never weaken/delete tests to get green. `[!shouldfail]` marks known issues in [roadmap.md](../../rules/roadmap.md); remove it when fixing the underlying bug.
5. Report preset/configuration, passed/total, failures and what could not run. Do not stage or commit.

Setup, direct CMake/CTest commands and test registration: [build-and-test.md](../../rules/build-and-test.md).
