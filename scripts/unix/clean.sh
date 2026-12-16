#!/usr/bin/env bash
# Deletes the build/ folder in this repository (CMake output and the vcpkg install tree).
# Usage: scripts/unix/clean.sh [--vcpkg-cache]
#   --vcpkg-cache  also deletes vcpkg's binary package cache, so the next
#                  configure rebuilds every package from source (slow).
source "$(dirname "$0")/common.sh"

# The only things this script may delete. Nothing else is ever touched.
BUILD_DIR="$ROOT/build"
CACHE_DIR="${XDG_CACHE_HOME:-$HOME/.cache}/vcpkg"

if [ -d "$BUILD_DIR" ]; then
	echo "Deleting $BUILD_DIR"
	rm -rf "$BUILD_DIR"
else
	echo "Nothing to delete: $BUILD_DIR does not exist."
fi

if [ "${1:-}" = "--vcpkg-cache" ]; then
	if [ -d "$CACHE_DIR" ]; then
		read -r -p "Delete the vcpkg binary cache $CACHE_DIR ? [y/N] " answer
		if [ "$answer" = "y" ] || [ "$answer" = "Y" ]; then
			rm -rf "$CACHE_DIR"
			echo "Deleted $CACHE_DIR"
		else
			echo "Kept $CACHE_DIR"
		fi
	else
		echo "No vcpkg binary cache at $CACHE_DIR."
	fi
fi
