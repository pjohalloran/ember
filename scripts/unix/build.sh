#!/usr/bin/env bash
# Builds the engine, configuring first if the preset has not been configured yet.
# Usage: scripts/unix/build.sh [preset] [debug|release]     (default: Debug)
source "$(dirname "$0")/common.sh"

PRESET="${1:-$DEFAULT_PRESET}"
set_config "${2:-debug}"
need cmake "Run scripts/unix/setup.sh."

if [ ! -f "build/$PRESET/CMakeCache.txt" ]; then
	"$ROOT/scripts/unix/configure.sh" "$PRESET" || exit 1
fi

cmake --build "build/$PRESET" --config "$CONFIG" || die "build failed"
