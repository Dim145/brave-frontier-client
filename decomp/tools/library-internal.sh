#!/usr/bin/env bash
# Inside the image: builds libbfdecomp.so in /output. See scripts/library.sh.
set -euo pipefail
. "$(dirname "$0")/options.sh"
B=build/library
mkdir -p "$B"
mapfile -t sources < <(python3 tools/replacements.py replacements/list.txt "$B")
objects=()
for s in "${sources[@]}"; do
    o="$B/$(basename "${s%.*}").o"
    # shellcheck disable=SC2086
    clang++ ${BF_CXXFLAGS:-$CXXFLAGS_DEFAULT} -c "$s" -o "$o"
    objects+=("$o")
done
clang --target=aarch64-none-linux-android21 -fpic -O2 -c "$B/table.c" -o "$B/table.o"
clang --target=aarch64-none-linux-android21 -c "$B/wrappers.S" -o "$B/wrappers.o"
printf '{\n  global: bfdecomp_table;\n  local: *;\n};\n' > "$B/exports.map"
clang++ --target=aarch64-none-linux-android21 -shared -fpic -nostdlib++ -o /output/libbfdecomp.so \
    "${objects[@]}" "$B/table.o" "$B/wrappers.o" \
    -L/game -lgame -L"$NDK/sources/cxx-stl/llvm-libc++/libs/arm64-v8a" -lc++_shared -llog \
    -Wl,--no-undefined -Wl,--version-script="$B/exports.map" -Wl,-soname,libbfdecomp.so \
    -Wl,-z,max-page-size=16384 -Wl,-z,common-page-size=16384 -Wl,--build-id
llvm-readelf -d /output/libbfdecomp.so | grep -E "NEEDED|SONAME"
llvm-readelf -lW /output/libbfdecomp.so | grep -E "LOAD|RELRO"
for o in "${objects[@]}"; do llvm-readelf -S "$o" | grep -q init_array && echo "static constructor: $o"; done
llvm-nm -D --defined-only /output/libbfdecomp.so
