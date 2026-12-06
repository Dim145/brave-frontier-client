#!/usr/bin/env bash
# libgame.so functions whose mangled symbol matches an expression: BF_LIBGAME=<libgame.so> scripts/inventory.sh <regex>
set -euo pipefail
exec "$(dirname "$0")/decomp.sh" bash -c 'cd tools && exec python3 inventory.py /game/libgame.so "$@"' -- "$@"
