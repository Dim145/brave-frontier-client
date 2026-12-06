#!/usr/bin/env bash
# Checks the JNI contract between the original native code and the built APK (tools/jni_contract.py).
#
#   scripts/contract.sh <original APK> <built APK>
#
# Exit code 0 if every Java method that the native code can call still exists, with the same
# signature and the same static and native modifiers.
set -euo pipefail

if [ $# -ne 2 ]; then
    sed -n '2,7p' "$0" >&2
    exit 2
fi

CLIENT="$(cd "$(dirname "$0")/.." && pwd)"
IMAGE="bf-client:build"
PLATFORM="linux/amd64"
abs() { (cd "$(dirname "$1")" && printf '%s/%s\n' "$(pwd)" "$(basename "$1")"); }
ORIG="$(abs "$1")"
NEW="$(abs "$2")"

if ! docker image inspect "$IMAGE" >/dev/null 2>&1; then
    docker build --platform "$PLATFORM" -t "$IMAGE" "$CLIENT/docker"
fi

COPYFILE_DISABLE=1 tar --no-xattrs -C "$CLIENT" -cf - tools |
    docker run --rm -i --platform "$PLATFORM" \
        -v "$(dirname "$ORIG"):/original:ro" -v "$(dirname "$NEW"):/built:ro" "$IMAGE" sh -c \
        'mkdir -p /client && tar -C /client -xf - && exec python3 -I /client/tools/jni_contract.py "$@"' \
        contract "/original/$(basename "$ORIG")" "/built/$(basename "$NEW")"
