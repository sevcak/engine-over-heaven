#!/usr/bin/env bash
# Builds the engine with GCC and Clang with warnings as errors, then lints every source and header.
# Uses its own build directories under build/, so it never disturbs a normal build.
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."

jobs=$(nproc)
half=$(( jobs > 1 ? jobs / 2 : 1 ))

build() {
    local name=$1 cc=$2 cxx=$3 dir=build/verify-$1
    mkdir -p "$dir"
    if { cmake -S . -B "$dir" -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_C_COMPILER="$cc" \
             -DCMAKE_CXX_COMPILER="$cxx" -DCMAKE_EXPORT_COMPILE_COMMANDS=ON \
             -DOVERHEAVEN_WARNINGS_AS_ERRORS=ON &&
         cmake --build "$dir" -j "$half" -- -k 0; } > "$dir/verify.log" 2>&1; then
        echo "PASS  build ($name)"
    else
        echo "FAIL  build ($name), full log in $dir/verify.log"
        grep -E "error|FAILED" "$dir/verify.log" | head -20
        return 1
    fi
}

status=0
build gcc gcc g++ & gcc_pid=$!
build clang clang clang++ & clang_pid=$!
wait "$gcc_pid" || status=1
# Linting needs the generated files of the Clang build.
wait "$clang_pid" || exit 1

tidy=(clang-tidy --experimental-custom-checks -p build/verify-clang --quiet)

# clang-tidy drops a custom check it can't parse without failing, so make sure all of them loaded.
expected=$(grep -c '^  - Name:' .clang-tidy)
loaded=$("${tidy[@]}" --list-checks | grep -c 'custom-oh-' || true)
if [[ $loaded -ne $expected ]]; then
    echo "FAIL  lint: only $loaded of $expected custom checks loaded"
    exit 1
fi

# Headers are linted on their own because misc-include-cleaner ignores included headers. This also
# proves that every header compiles by itself. Untracked files count too, unless ignored.
log=build/verify-clang/tidy.log
if git ls-files -z --cached --others --exclude-standard -- \
        'src/*.[ch]pp' 'apps/*.[ch]pp' 'tests/*.[ch]pp' |
    while IFS= read -r -d "" file; do if [[ -f $file ]]; then printf "%s\0" "$file"; fi; done |
    xargs -0 -P "$jobs" -n 2 "${tidy[@]}" --warnings-as-errors='*' > "$log" 2>&1; then
    echo "PASS  lint"
else
    echo "FAIL  lint, full log in $log"
    grep -E "(warning|error):" "$log" | sort -u | head -40
    status=1
fi

exit "$status"
