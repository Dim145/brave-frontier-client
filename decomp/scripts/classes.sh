#!/usr/bin/env bash
# Compiles the whole classes of src/classes/ and compares their functions, constants and vtables with
# libgame.so, then links them together (about 5 to 10 minutes on an Apple Silicon Mac).
#   BF_LIBGAME=<libgame.so> BF_DECOMPFRONTIER=<decompfrontier clone> scripts/classes.sh
# Exit code 0 when only the functions of src/classes/different.txt differ.
set -euo pipefail
: "${BF_DECOMPFRONTIER:?clone of decompfrontier/client (cocos2d-x 2.0.3 headers)}"
exec "$(dirname "$0")/decomp.sh" python3 tools/classes.py
