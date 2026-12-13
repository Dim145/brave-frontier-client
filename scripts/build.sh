#!/usr/bin/env bash
# Builds the client APK in Docker (nothing is installed on the host).
#
#   scripts/build.sh <source APK> <output APK> [keystore.properties] [package] [display name]
#
# - source APK: the original Global 2.19.6.0 APK, or an already patched APK (host, accounts, language…);
#   only its native code, assets/ and icons are taken.
# - keystore.properties: storeFile, alias, password; the keystore is looked up next to it.
#   Without this file, the output APK is not signed.
# - package: sg.gumi.bravefrontdev by default; display name: "BF Dev (local)" by default.
# - BF_NATIVE="lib1.so:lib2.so": added native libraries (libbfdecomp.so).
# - BF_ASSETS="dossier1:dossier2": game files added to assets/ (for example, for the accounts
#   and language patches, the transfer screens and the text_local.csv with a French column).
#
# The bf-client:build image is built on the first call (docker/Dockerfile); the Gradle cache
# lives in the bf-client-gradle volume.
set -euo pipefail

if [ $# -lt 2 ]; then
    sed -n '2,15p' "$0" >&2
    exit 2
fi

CLIENT="$(cd "$(dirname "$0")/.." && pwd)"
IMAGE="bf-client:build"
abs() { (cd "$(dirname "$1")" && printf '%s/%s\n' "$(pwd)" "$(basename "$1")"); }

SRC="$(abs "$1")"
mkdir -p "$(dirname "$2")"
OUT="$(abs "$2")"
[ -f "$SRC" ] || { echo "source APK not found: $1" >&2; exit 1; }

# aapt2 and the Linux build-tools only exist for x86_64: on an Apple Silicon Mac, Docker Desktop
# runs the image through Rosetta.
PLATFORM="linux/amd64"
if ! docker image inspect "$IMAGE" >/dev/null 2>&1; then
    docker build --platform "$PLATFORM" -t "$IMAGE" "$CLIENT/docker"
fi

ARGS=(--apk "/input/$(basename "$SRC")" --output "/output/$(basename "$OUT")")
MOUNTS=(-v "$(dirname "$SRC"):/input:ro" -v bf-client-gradle:/cache/gradle)
if [ $# -ge 3 ] && [ -n "$3" ]; then
    PROPS="$(abs "$3")"
    MOUNTS+=(-v "$(dirname "$PROPS"):/keys:ro")
    ARGS+=(--props "/keys/$(basename "$PROPS")")
fi
IFS=':' read -r -a EXTRAS <<< "${BF_ASSETS:-}"
k=0
for d in ${EXTRAS[@]+"${EXTRAS[@]}"}; do
    [ -n "$d" ] || continue
    [ -d "$d" ] || { echo "BF_ASSETS: directory not found: $d" >&2; exit 1; }
    MOUNTS+=(-v "$(cd "$d" && pwd):/assets/$k:ro")
    ARGS+=(--assets "/assets/$k")
    k=$((k + 1))
done
# BF_NATIVE="lib1.so:lib2.so": native libraries added to lib/arm64-v8a (for example
# libbfdecomp.so, decompiled functions: decomp/README.md).
IFS=':' read -r -a NATIVES <<< "${BF_NATIVE:-}"
k=0
for f in ${NATIVES[@]+"${NATIVES[@]}"}; do
    [ -n "$f" ] || continue
    [ -f "$f" ] || { echo "BF_NATIVE: file not found: $f" >&2; exit 1; }
    MOUNTS+=(-v "$(cd "$(dirname "$f")" && pwd)/$(basename "$f"):/native/$k/$(basename "$f"):ro")
    ARGS+=(--native "/native/$k/$(basename "$f")")
    k=$((k + 1))
done
[ $# -ge 4 ] && ARGS+=(--package "$4")
[ $# -ge 5 ] && ARGS+=(--name "$5")

# The sources go in and the APK comes out through tar streams, not mounts: under load, Docker
# Desktop can serve a stale version of a modified file, and once wrote an output APK full of
# zeros through the mount (apksigner then fails on "Not a Local File Header"). The build's own
# messages go to stderr, stdout carries the APK and its SHA-256, checked here before the APK
# takes its place.
STAGE="$(mktemp -d "$(dirname "$OUT")/.build-XXXXXX")"
trap 'rm -rf "$STAGE"' EXIT
COPYFILE_DISABLE=1 tar --no-xattrs -C "$CLIENT" --exclude=./app/build --exclude=./build --exclude=./.gradle --exclude=./.git -cf - . |
    docker run --rm -i --platform "$PLATFORM" "${MOUNTS[@]}" "$IMAGE" sh -c \
        'mkdir -p /client /output && tar -C /client -xf - && python3 -I /client/tools/build.py "$@" >&2 &&
         cd /output && sha256sum -- * > /tmp/SHA256SUMS && mv /tmp/SHA256SUMS . && tar -cf - .' \
        build "${ARGS[@]}" |
    tar -C "$STAGE" -xf -
SUM=(shasum -a 256)
command -v sha256sum >/dev/null && SUM=(sha256sum)
(cd "$STAGE" && "${SUM[@]}" -c --quiet SHA256SUMS) || { echo "the APK came out damaged" >&2; exit 1; }
mv -f "$STAGE/$(basename "$OUT")" "$OUT"
echo "Copied to $OUT"
