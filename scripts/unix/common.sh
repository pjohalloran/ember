#!/usr/bin/env bash
# Shared helpers for the scripts in this folder. Source it, do not run it.

# Always work from the repository root, wherever the script was started.
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
cd "$ROOT" || exit 1

die()
{
	echo "error: $*" >&2
	exit 1
}

need()
{
	command -v "$1" > /dev/null 2>&1 || die "'$1' is not installed. $2"
}

# Default preset for this OS (see CMakePresets.json).
case "$(uname -s)" in
	Darwin) DEFAULT_PRESET="macos-ninja" ;;
	Linux)  DEFAULT_PRESET="linux-ninja" ;;
	*)      die "unsupported OS '$(uname -s)'. On Windows use the .bat scripts." ;;
esac

# vcpkg: use VCPKG_ROOT if set, else ~/vcpkg when it exists.
if [ -z "${VCPKG_ROOT:-}" ] && [ -d "$HOME/vcpkg" ]; then
	export VCPKG_ROOT="$HOME/vcpkg"
fi

# Sets CONFIG to "Debug" or "Release" from the argument (default debug).
# Not called in a $(...) so that die() really stops the script.
set_config()
{
	case "$(echo "${1:-debug}" | tr '[:upper:]' '[:lower:]')" in
		debug)   CONFIG="Debug" ;;
		release) CONFIG="Release" ;;
		*)       die "unknown configuration '$1' (use debug or release)" ;;
	esac
}

require_vcpkg()
{
	[ -n "${VCPKG_ROOT:-}" ] && [ -d "$VCPKG_ROOT" ] || die "VCPKG_ROOT is not set. Run scripts/unix/setup.sh first."
}
