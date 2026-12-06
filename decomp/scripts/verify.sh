#!/usr/bin/env bash
# Compiles files of src/ with NDK r21e and compares their functions with libgame.so.
#   BF_LIBGAME=<libgame.so> scripts/verify.sh src/File.cpp... [-- compare.py options]
# Useful options: --sym <mangled name> (a single function), --diff (side-by-side disassembly).
# BF_CXXFLAGS replaces the compilation options (calibration).
set -euo pipefail
exec "$(dirname "$0")/decomp.sh" bash tools/verify-internal.sh "$@"
