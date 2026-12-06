#!/usr/bin/env bash
# Builds libbfdecomp.so: the functions of replacements/list.txt, in decompiled version, that the
# mod loader of the client puts in place of the originals (BF_NATIVE of scripts/build.sh).
#   BF_LIBGAME=<libgame.so> BF_DECOMPFRONTIER=<clone> BF_OUTPUT=<directory> scripts/library.sh
set -euo pipefail
: "${BF_OUTPUT:?output directory of libbfdecomp.so}"
exec "$(dirname "$0")/decomp.sh" bash tools/library-internal.sh
