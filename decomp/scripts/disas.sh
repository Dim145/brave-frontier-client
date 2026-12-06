#!/usr/bin/env bash
# Disassembles functions of libgame.so, with named targets: BF_LIBGAME=<libgame.so> scripts/disas.sh <mangled symbol | 0xaddress[:size]>...
set -euo pipefail
exec "$(dirname "$0")/decomp.sh" bash -c 'cd tools && exec python3 disas.py /game/libgame.so "$@"' -- "$@"
