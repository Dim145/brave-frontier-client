#!/usr/bin/env bash
# Inside the image: compiles then compares. See scripts/verify.sh.
set -euo pipefail
sources=() ; options=()
while [[ $# -gt 0 ]]; do
    if [[ "$1" == "--" ]]; then shift; options=("$@"); break; fi
    sources+=("$1"); shift
done
. "$(dirname "$0")/options.sh"
mkdir -p build
objects=()
for s in "${sources[@]}"; do
    o="build/$(basename "${s%.*}").o"
    include=()
    [[ "$s" == src/classes/* ]] && include=(-Isrc/classes/include)   # whole classes have their own headers
    # shellcheck disable=SC2086
    clang++ ${include[@]+"${include[@]}"} ${BF_CXXFLAGS:-$CXXFLAGS_DEFAULT} -c "$s" -o "$o"
    objects+=("$o")
done
cd tools
exec python3 compare.py /game/libgame.so "${objects[@]/#/../}" ${options[@]+"${options[@]}"}
