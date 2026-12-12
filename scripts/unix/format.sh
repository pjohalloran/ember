#!/usr/bin/env bash
# Runs clang-format on the C/C++ files you changed (modified, staged or new).
# Skips src/thirdparty/ and src/flextGL/ (generated), and never touches anything else.
# Usage: scripts/unix/format.sh
source "$(dirname "$0")/common.sh"

need clang-format "macOS: brew install clang-format."

# Changed and untracked files, one per line.
FILES="$( { git diff --name-only --diff-filter=ACMR HEAD; git ls-files --others --exclude-standard; } | sort -u )"

COUNT=0
while IFS= read -r f; do
	case "$f" in
		src/thirdparty/*|src/flextGL/*|build/*) continue ;;
		*.h|*.hpp|*.c|*.cpp) ;;
		*) continue ;;
	esac
	[ -f "$f" ] || continue
	echo "formatting $f"
	clang-format -i "$f" || die "clang-format failed on $f"
	COUNT=$((COUNT + 1))
done <<< "$FILES"

echo "Formatted $COUNT file(s). Review the result with: git diff"
