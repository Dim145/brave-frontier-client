#!/usr/bin/env bash
# Entries of a vtable: BF_LIBGAME=<libgame.so> scripts/vtable.sh <mangled class, e.g. 15StampSetMstList>...
set -euo pipefail
exec "$(dirname "$0")/decomp.sh" bash -c 'cd tools && exec python3 vtable.py /game/libgame.so "$@"' -- "$@"
