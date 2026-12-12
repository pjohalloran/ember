#!/usr/bin/env bash
# Checks the build tools and installs vcpkg (to ~/vcpkg) if it is missing.
# Usage: scripts/unix/setup.sh
source "$(dirname "$0")/common.sh"

need git "Install it with your package manager (macOS: xcode-select --install)."
need cmake "macOS: brew install cmake. Linux: use your package manager."
need ninja "macOS: brew install ninja. Linux: use your package manager."
if [ "$(uname -s)" = "Darwin" ]; then
	need pkg-config "macOS: brew install pkgconf (vcpkg needs it to build glfw)."
fi

VCPKG_DIR="${VCPKG_ROOT:-$HOME/vcpkg}"
if [ ! -d "$VCPKG_DIR" ]; then
	echo "Cloning vcpkg to $VCPKG_DIR (a full clone, vcpkg needs the history)..."
	git clone https://github.com/microsoft/vcpkg.git "$VCPKG_DIR" || die "could not clone vcpkg"
fi
if [ ! -x "$VCPKG_DIR/vcpkg" ]; then
	"$VCPKG_DIR/bootstrap-vcpkg.sh" -disableMetrics || die "vcpkg bootstrap failed"
fi

echo "Initializing git submodules (string_id, Remotery, flextGL)..."
git submodule update --init || die "could not update the submodules"

echo
echo "Setup done. Add this to your shell profile (~/.zshrc or ~/.bashrc):"
echo "    export VCPKG_ROOT=\"$VCPKG_DIR\""
