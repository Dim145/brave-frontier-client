#!/usr/bin/env bash
# Runs the JVM tests of the client's plain Java classes (app/src/jvmTest) in the bf-client:build image:
# the renaming of stored preferences (bfclient.update.StoredNames), the push messages of both
# contracts (bfclient.push.Payload), the ids of disabled mods (bfclient.mod.ModIds).
#
#   scripts/jvm-test.sh
#
# These classes use the Java library only: they compile and run on the JDK of the image, without Android.
set -euo pipefail

CLIENT="$(cd "$(dirname "$0")/.." && pwd)"
IMAGE="bf-client:build"
PLATFORM="linux/amd64"
if ! docker image inspect "$IMAGE" >/dev/null 2>&1; then
    docker build --platform "$PLATFORM" -t "$IMAGE" "$CLIENT/docker"
fi

M=app/src/main/java
COPYFILE_DISABLE=1 tar --no-xattrs -C "$CLIENT" -cf - app/src/jvmTest \
    "$M/bfclient/update/StoredNames.java" "$M/bfclient/push/Payload.java" "$M/bfclient/mod/ModIds.java" |
    docker run --rm -i --platform "$PLATFORM" "$IMAGE" bash -c '
set -euo pipefail
mkdir -p /client /tmp/classes && tar -C /client -xf - && cd /client
javac -Xlint:all -Werror --release 8 -d /tmp/classes \
    $(find app/src/jvmTest app/src/main -name "*.java")
exec java -cp /tmp/classes bfclient.test.AllTests' jvm-test
