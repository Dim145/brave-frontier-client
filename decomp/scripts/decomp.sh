#!/usr/bin/env bash
# Runs a command in the decompilation image (bf-client:decomp).
#   BF_LIBGAME=<original libgame.so> scripts/decomp.sh <command…>
# decomp/ is copied into the container at /decomp (tar stream: Docker Desktop sometimes serves a stale
# mount); libgame.so is mounted read-only at /game/libgame.so, the decompfrontier clone
# ($BF_DECOMPFRONTIER) at /df. Outputs go to $BF_OUTPUT (mounted at /output) if it is given.
set -euo pipefail

DECOMP="$(cd "$(dirname "$0")/.." && pwd)"
IMAGE="bf-client:decomp"
: "${BF_LIBGAME:?path of the libgame.so of the game, arm64, Build ID d0c5b70a}"
LIB="$(cd "$(dirname "$BF_LIBGAME")" && pwd)/$(basename "$BF_LIBGAME")"

if ! docker image inspect "$IMAGE" >/dev/null 2>&1; then
    docker build --platform linux/amd64 -t "$IMAGE" "$DECOMP/docker"
fi

VOL=(-v "$LIB:/game/libgame.so:ro")
# cocos2d-x 2.0.3 and CCMutableArray headers: clone of decompfrontier/client (pinned commit), read-only.
if [[ -n "${BF_DECOMPFRONTIER:-}" ]]; then
    VOL+=(-v "$(cd "$BF_DECOMPFRONTIER" && pwd):/df:ro")
fi
# Index of libgame.so cached between two runs (tools/bfelf.py).
VOL+=(-v bf-client-decomp-cache:/cache)
[[ -n "${BF_CXXFLAGS:-}" ]] && VOL+=(-e BF_CXXFLAGS)
if [[ -n "${BF_OUTPUT:-}" ]]; then
    mkdir -p "$BF_OUTPUT"
    VOL+=(-v "$(cd "$BF_OUTPUT" && pwd):/output")
fi

COPYFILE_DISABLE=1 tar --no-xattrs -C "$DECOMP" --exclude ./build -cf - . \
  | docker run --rm -i --platform linux/amd64 "${VOL[@]}" "$IMAGE" \
      bash -c 'tar -xf - -C /decomp && cd /decomp && exec "$@"' -- "$@"
