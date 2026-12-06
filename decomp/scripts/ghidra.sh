#!/usr/bin/env bash
# Headless Ghidra (image bf-client:ghidra), C pseudo-code of libgame.so functions.
#   BF_LIBGAME=<libgame.so> BF_OUTPUT=<dir> scripts/ghidra.sh quick <list>
#       without prior analysis (6 to 8 min): import into a throwaway project, at base address 0;
#       called functions and read strings are named from our tools (tools/ghidra_hints.py)
#   BF_LIBGAME=<libgame.so> scripts/ghidra.sh analyze            # full analysis, in the volume
#   BF_LIBGAME=<libgame.so> BF_OUTPUT=<dir> scripts/ghidra.sh export <list>   # from the analysis
# <list>: a mangled symbol at the start of each line; the pseudo-code goes to <dir>/<symbol>.c.
# The scripts and the list go through a tar stream (Docker Desktop sometimes serves a stale mount).
set -euo pipefail

DECOMP="$(cd "$(dirname "$0")/.." && pwd)"
IMAGE="bf-client:ghidra"
: "${BF_LIBGAME:?path of the libgame.so of the game}"
LIB="$(cd "$(dirname "$BF_LIBGAME")" && pwd)/$(basename "$BF_LIBGAME")"

if ! docker image inspect "$IMAGE" >/dev/null 2>&1; then
    docker build --platform linux/amd64 -t "$IMAGE" "$DECOMP/docker/ghidra"
fi

MODE="${1:-}"
case "$MODE" in
    analyze) ;;
    quick|export)
        : "${BF_OUTPUT:?output directory}"
        mkdir -p "$BF_OUTPUT"
        [[ -f "${2:-}" ]] || { echo "list missing: ${2:-}" >&2; exit 2; } ;;
    *) echo "usage: $0 quick <list> | analyze | export <list>" >&2; exit 2 ;;
esac

WORK="$(mktemp -d "${TMPDIR:-/tmp}/bf-ghidra.XXXXXX")"
trap 'rm -rf "$WORK"' EXIT
cp "$DECOMP"/tools/ghidra/*.java "$WORK/"
if [[ "$MODE" != analyze ]]; then
    # shellcheck disable=SC2207
    SYMS=($(awk 'NF {print $1}' "$2"))
    printf '%s\n' "${SYMS[@]}" > "$WORK/list.txt"
    : > "$WORK/hints.txt"
fi
if [[ "$MODE" == quick ]]; then
    "$DECOMP/scripts/decomp.sh" bash -c 'cd tools && exec python3 ghidra_hints.py /game/libgame.so "$@"' -- "${SYMS[@]}" > "$WORK/hints.txt"
fi

H='/opt/ghidra/support/analyzeHeadless'
case "$MODE" in
    quick)
        CMD="$H /tmp scratch -scriptPath /work -import /game/libgame.so -loader ElfLoader -loader-imagebase 0 \
-noanalysis -deleteProject -postScript Exporter.java /work/list.txt /output /work/hints.txt" ;;
    analyze)
        CMD="$H /project libgame -scriptPath /work -import /game/libgame.so -loader ElfLoader -loader-imagebase 0 \
-overwrite -preScript AnalysisSettings.java -max-cpu ${BF_CPU:-6}" ;;
    export)
        CMD="$H /project libgame -scriptPath /work -process libgame.so -noanalysis -readOnly \
-postScript Exporter.java /work/list.txt /output /work/hints.txt" ;;
esac
VOL=(-v "$LIB:/game/libgame.so:ro" -v bf-client-ghidra:/project)
[[ "$MODE" != analyze ]] && VOL+=(-v "$(cd "$BF_OUTPUT" && pwd):/output")
COPYFILE_DISABLE=1 tar --no-xattrs -C "$WORK" -cf - . \
  | docker run --rm -i --platform linux/amd64 -e MAXMEM="${BF_MAXMEM:-5G}" "${VOL[@]}" "$IMAGE" \
      bash -c "mkdir -p /work && tar -xf - -C /work && exec $CMD"
