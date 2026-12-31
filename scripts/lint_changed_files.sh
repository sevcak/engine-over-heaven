#!/usr/bin/env bash
# Lints the files changed since the last commit, then again after every save. VS Code runs it in the
# background instead of the C/C++ extension's own linting, which guesses the compiler flags of headers
# and then reports false warnings. The begin and end lines are read by .vscode/tasks.json.
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."

files=('src/*.[ch]pp' 'apps/*.[ch]pp' 'tests/*.[ch]pp')
stamp=$(mktemp)
trap 'rm -f "$stamp"' EXIT

while true; do
    touch "$stamp"
    echo "lint: begin"
    if [[ -f build/compile_commands.json ]]; then
        { git diff --name-only --diff-filter=d HEAD -- "${files[@]}"
          git ls-files --others --exclude-standard -- "${files[@]}"; } |
            sed "s|^|$PWD/|" |
            xargs -r -d '\n' -P 4 -n 1 clang-tidy --experimental-custom-checks -p build --quiet \
                2> /dev/null || true
    else
        echo "No build/compile_commands.json. Configure the project with CMake first."
    fi
    echo "lint: end"
    until [[ -n $(find src apps tests -name '*.[ch]pp' -newer "$stamp" -print -quit) ]]; do
        sleep 1
    done
done
