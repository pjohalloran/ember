#!/usr/bin/env bash
# Checks the build tools and installs vcpkg (to ~/vcpkg) if it is missing.
# Usage: scripts/unix/setup.sh
source "$(dirname "$0")/common.sh"

need git "Install it with your package manager (macOS: xcode-select --install)."
need cmake "macOS: brew install cmake. Linux: use your package manager."
need ninja "macOS: brew install ninja. Linux: use your package manager (ninja-build on Debian and Ubuntu)."
if [ "$(uname -s)" = "Darwin" ]; then
	need pkg-config "macOS: brew install pkgconf (vcpkg needs it to build glfw)."
fi

# ember needs CMake 3.25 or newer (some distros ship older, e.g. Ubuntu 22.04 has 3.22).
CMAKE_VERSION="$(cmake --version | head -n 1 | sed 's/[^0-9]*\([0-9][0-9.]*\).*/\1/')"
if [ "$(printf '%s\n3.25\n' "$CMAKE_VERSION" | sort -V | head -n 1)" != "3.25" ]; then
	die "cmake $CMAKE_VERSION is too old, ember needs 3.25 or newer. Install a newer one (pip install cmake, snap install cmake --classic, or https://cmake.org)."
fi

if [ "$(uname -s)" = "Linux" ]; then
	need curl "vcpkg needs curl, zip, unzip and tar (Debian and Ubuntu: sudo apt install curl zip unzip tar)."
	need zip "vcpkg needs curl, zip, unzip and tar (Debian and Ubuntu: sudo apt install curl zip unzip tar)."
	need unzip "vcpkg needs curl, zip, unzip and tar (Debian and Ubuntu: sudo apt install curl zip unzip tar)."
	need tar "vcpkg needs curl, zip, unzip and tar (Debian and Ubuntu: sudo apt install curl zip unzip tar)."
	need pkg-config "Debian and Ubuntu: sudo apt install pkg-config. Fedora: pkgconf-pkg-config."
	if ! command -v c++ > /dev/null 2>&1 && ! command -v g++ > /dev/null 2>&1 && ! command -v clang++ > /dev/null 2>&1; then
		die "no C++ compiler found. Debian and Ubuntu: sudo apt install build-essential. Fedora: sudo dnf install gcc-c++. Arch: sudo pacman -S base-devel."
	fi

	# Libraries glfw needs to build (X11 and Wayland) and OpenGL headers. Checked through pkg-config.
	MISSING=""
	for module in x11 xrandr xinerama xcursor xi xext gl xkbcommon wayland-client; do
		pkg-config --exists "$module" || MISSING="$MISSING $module"
	done
	if [ -n "$MISSING" ]; then
		echo "Missing development packages (pkg-config modules:$MISSING)." >&2
		echo "Debian and Ubuntu:" >&2
		echo "    sudo apt install libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libxext-dev libgl-dev libxkbcommon-dev libwayland-dev wayland-protocols extra-cmake-modules autoconf autoconf-archive automake libtool" >&2
		echo "Fedora:" >&2
		echo "    sudo dnf install libX11-devel libXrandr-devel libXinerama-devel libXcursor-devel libXi-devel libXext-devel mesa-libGL-devel libxkbcommon-devel wayland-devel wayland-protocols-devel extra-cmake-modules" >&2
		echo "Arch:" >&2
		echo "    sudo pacman -S libx11 libxrandr libxinerama libxcursor libxi libxext mesa libxkbcommon wayland wayland-protocols extra-cmake-modules" >&2
		die "install the packages above, then run this script again."
	fi
fi

VCPKG_DIR="${VCPKG_ROOT:-$HOME/vcpkg}"
if [ ! -d "$VCPKG_DIR" ]; then
	echo "Cloning vcpkg to $VCPKG_DIR (a full clone, vcpkg needs the history)..."
	git clone https://github.com/microsoft/vcpkg.git "$VCPKG_DIR" || die "could not clone vcpkg"
fi
if [ ! -x "$VCPKG_DIR/vcpkg" ]; then
	"$VCPKG_DIR/bootstrap-vcpkg.sh" -disableMetrics || die "vcpkg bootstrap failed"
fi

echo
echo "Setup done. Add this to your shell profile (~/.zshrc or ~/.bashrc):"
echo "    export VCPKG_ROOT=\"$VCPKG_DIR\""
