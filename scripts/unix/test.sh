#!/usr/bin/env bash
# Builds, then runs the unit tests with ctest. Extra arguments go to ctest (for example -R Vector3).
# Usage: scripts/unix/test.sh [preset] [debug|release] [ctest args...]
source "$(dirname "$0")/common.sh"

PRESET="${1:-$DEFAULT_PRESET}"
set_config "${2:-debug}"
shift 2 2> /dev/null || shift $#
need ctest "Run scripts/unix/setup.sh."

"$ROOT/scripts/unix/build.sh" "$PRESET" "$CONFIG" || exit 1

ctest --preset "$PRESET-$(echo "$CONFIG" | tr '[:upper:]' '[:lower:]')" "$@" || die "tests failed"
