#!/usr/bin/env bash
# macOS only: configures the Xcode preset and opens the project in Xcode.
# Usage: scripts/unix/xcode.sh
source "$(dirname "$0")/common.sh"

[ "$(uname -s)" = "Darwin" ] || die "Xcode is only available on macOS."

"$ROOT/scripts/unix/configure.sh" macos-xcode || exit 1
open "build/macos-xcode/ember.xcodeproj" || die "could not open the Xcode project"
