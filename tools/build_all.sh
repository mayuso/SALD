#!/usr/bin/env bash
# Builds SALD on its own, then SALD-Breakout and SALD-Sandbox3D against the
# workspace's SALD checkout (SALD_SOURCE_DIR=<workspace>/SALD), not their
# vendor/sald submodules. Each repo builds into <workspace>/build/<repo>, with
# its build log and a per-target warning count.
#
# Usage: build_all.sh [--release]    (Debug by default)
set -euo pipefail

config=Debug
for arg in "$@"; do
    case "$arg" in
        --release) config=Release ;;
        --debug) config=Debug ;;
        -h|--help) sed -n '2,7p' "$0"; exit 0 ;;
        *) echo "Unknown option: $arg (use --release or --debug)" >&2; exit 2 ;;
    esac
done

script_dir=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
workspace=$(cd "$script_dir/../.." && pwd)
# Git Bash on Windows: hand cmake.exe a C:/... path, not /c/...
if command -v cygpath >/dev/null 2>&1; then
    workspace=$(cygpath -m "$workspace")
fi
sald_dir="$workspace/SALD"

# A bare --parallel means unlimited `make -j` with Makefiles, which runs CI
# runners out of memory on assimp. Override with SALD_BUILD_JOBS.
jobs=${SALD_BUILD_JOBS:-$(nproc 2>/dev/null || echo 2)}

# Unique compiler/linker/MSBuild warnings in a log, counted per target.
# MSBuild repeats each warning in its end-of-build summary, hence sort -u.
summarize_warnings() {
    local log=$1
    local warnings
    warnings=$(grep -E ': warning [A-Z]+[0-9]+:|: warning:' "$log" | sed -E 's/^[[:space:]]*([0-9]+>)?//' | sort -u || true)
    if [[ -z "$warnings" ]]; then
        echo "    warnings: 0"
        return
    fi
    echo "$warnings" | awk '
        {
            target = "(no target)"
            if (match($0, /\[[^]]*\.vcxproj\][[:space:]]*$/)) {
                t = substr($0, RSTART + 1, RLENGTH - 1)
                sub(/\.vcxproj\].*$/, "", t)
                n = split(t, parts, /[\\\/]/)
                target = parts[n]
            }
            count[target]++
            total++
        }
        END {
            printf "    warnings: %d\n", total
            for (t in count) printf "      %-28s %d\n", t, count[t]
        }'
}

build_repo() {
    local repo=$1
    shift
    local src="$workspace/$repo"
    local bin="$workspace/build/$repo"
    local log="$bin/build-$config.log"

    echo "==> $repo ($config)"
    cmake -S "$src" -B "$bin" -DCMAKE_BUILD_TYPE="$config" "$@"
    cmake --build "$bin" --config "$config" --parallel "$jobs" 2>&1 | tee "$log"
    summary+=("$repo" "$(summarize_warnings "$log")")
}

summary=()
build_repo SALD
build_repo SALD-Breakout "-DSALD_SOURCE_DIR=$sald_dir"
build_repo SALD-Sandbox3D "-DSALD_SOURCE_DIR=$sald_dir"

echo
echo "==> Build summary ($config)"
for ((i = 0; i < ${#summary[@]}; i += 2)); do
    echo "  ${summary[i]}"
    echo "${summary[i + 1]}"
done
