#!/usr/bin/env bash
# Prints the refactor's tracking metrics for the workspace this script lives in:
# - non-blank lines of the big game layers and of SALD/src (*.cpp, *.h)
# - SALD source files that call gl* directly, outside Platform/OpenGL
# - uniform names engine code sets as strings: SetInt/SetFloat/SetFloat3/SetMat4
#   calls whose name is a string literal or a buffer filled by snprintf
# plus the date and each repo's commit. Line comments (//) are ignored; block
# comments are not.
#
# Usage: metrics.sh
set -euo pipefail

script_dir=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
workspace=$(cd "$script_dir/../.." && pwd)
src="$workspace/SALD/src"

# Engine sources, one path per line, in a stable order
engine_files() {
    find "$src" -type f \( -name '*.cpp' -o -name '*.h' \) | LC_ALL=C sort
}

non_blank() {
    # Per file, then summed: concatenating would merge the last line of a file
    # without a final newline into the next file's first line
    local total=0 n file
    for file in "$@"; do
        n=$(grep -c '[^[:space:]]' "$file" || true)
        total=$((total + n))
    done
    echo "$total"
}

# File contents with // comments removed
strip_comments() {
    sed -E 's://.*$::' "$1"
}

commit_of() {
    local repo="$workspace/$1"
    local hash
    hash=$(git -C "$repo" rev-parse --short HEAD)
    if [[ -n "$(git -C "$repo" status --porcelain)" ]]; then
        echo "$hash + uncommitted changes"
    else
        echo "$hash"
    fi
}

setter='\b(SetInt|SetFloat|SetFloat3|SetMat4)[[:space:]]*\([[:space:]]*'

gl_files=0
literal_names=0
snprintf_names=0
while IFS= read -r file; do
    code=$(strip_comments "$file")
    rel=${file#"$src/"}

    if [[ $rel != Platform/OpenGL/* ]] && grep -qE '\bgl[A-Z][A-Za-z0-9_]*[[:space:]]*\(' <<<"$code"; then
        gl_files=$((gl_files + 1))
    fi

    n=$(grep -cE "$setter\"" <<<"$code" || true)
    literal_names=$((literal_names + n))

    # Buffers written by snprintf in this file, then setter calls naming them
    buffers=$(grep -oE 'snprintf[[:space:]]*\([[:space:]]*[A-Za-z_][A-Za-z0-9_]*' <<<"$code" |
        sed -E 's/.*\([[:space:]]*//' | sort -u | paste -sd'|' - || true)
    if [[ -n "$buffers" ]]; then
        n=$(grep -cE "$setter($buffers)[[:space:]]*," <<<"$code" || true)
        snprintf_names=$((snprintf_names + n))
    fi
done < <(engine_files)

mapfile -t all_engine_files < <(engine_files)

echo "Date: $(date +%Y-%m-%d)"
echo "Commits: SALD $(commit_of SALD), SALD-Breakout $(commit_of SALD-Breakout), SALD-Sandbox3D $(commit_of SALD-Sandbox3D)"
echo
echo "Non-blank lines"
printf '  %-36s %6d\n' "SALD-Sandbox3D/src/SandboxLayer.cpp" "$(non_blank "$workspace/SALD-Sandbox3D/src/SandboxLayer.cpp")"
printf '  %-36s %6d\n' "SALD-Sandbox3D/src/TownLayer.cpp" "$(non_blank "$workspace/SALD-Sandbox3D/src/TownLayer.cpp")"
printf '  %-36s %6d\n' "SALD-Breakout/src/GameLayer.cpp" "$(non_blank "$workspace/SALD-Breakout/src/GameLayer.cpp")"
printf '  %-36s %6d\n' "SALD/src (${#all_engine_files[@]} .cpp/.h files)" "$(non_blank "${all_engine_files[@]}")"
echo
echo "SALD files calling gl* outside Platform/OpenGL: $gl_files"
echo "String uniform names set by engine code:        $((literal_names + snprintf_names)) ($literal_names literal, $snprintf_names snprintf-built)"
