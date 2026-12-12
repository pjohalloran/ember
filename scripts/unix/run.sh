#!/usr/bin/env bash
# Builds, then launches the ember-test demo.
# Usage: scripts/unix/run.sh [preset] [debug|release]
source "$(dirname "$0")/common.sh"

PRESET="${1:-$DEFAULT_PRESET}"
set_config "${2:-debug}"

"$ROOT/scripts/unix/build.sh" "$PRESET" "$CONFIG" || exit 1

EXE="build/$PRESET/bin/$CONFIG/ember-test"
[ -x "$EXE" ] || die "$EXE was not found after the build"

# Run from the build folder so the log files land there, not in the source tree.
cd "build/$PRESET" && "./bin/$CONFIG/ember-test"
