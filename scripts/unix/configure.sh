#!/usr/bin/env bash
# Runs the CMake configure step (this also installs the vcpkg packages).
# Usage: scripts/unix/configure.sh [preset]     (default: macos-ninja or linux-ninja)
source "$(dirname "$0")/common.sh"

PRESET="${1:-$DEFAULT_PRESET}"
need cmake "Run scripts/unix/setup.sh."
require_vcpkg

cmake --preset "$PRESET" || die "configure failed for preset '$PRESET'"
