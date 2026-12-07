#!/usr/bin/env bash
# Inside the image: generates trivial functions by rule (autogen.py), compiles them in parallel and
# compares them with libgame.so. Prints the identical count per rule. With an /output mount
# (BF_OUTPUT), copies there the sources that were judged, kinds.json and the verdicts.
#   autogen-internal.sh [autogen.py options]
set -euo pipefail
. "$(dirname "$0")/options.sh"
export CXXFLAGS_DEFAULT
out=build/autogen
rm -rf "$out" && mkdir -p "$out"
(cd tools && python3 autogen.py /game/libgame.so "../$out" "$@")
# shellcheck disable=SC2016
find "$out" -name '*.cpp' -print0 | xargs -0 -P "$(nproc)" -n 1 sh -c \
    'clang++ $CXXFLAGS_DEFAULT -c "$1" -o "${1%.cpp}.o" 2>"${1%.cpp}.err" || echo "compile error: $1"' _
objects=("$out"/*.o)
cd tools
python3 compare.py /game/libgame.so "${objects[@]/#/../}" --json ../build/autogen.json >/dev/null || true
python3 - <<'PY'
import collections, json
kinds = json.load(open('../build/autogen/kinds.json'))
seen, ok = collections.Counter(), collections.Counter()
for line in open('../build/autogen.json'):
    r = json.loads(line)
    k = kinds.get(r['sym'])
    if k is None:
        continue
    seen[k] += 1
    ok[k] += r['status'] == 'identical'
for k in sorted(seen):
    print(f'{k:8s} {ok[k]:5d} / {seen[k]:5d} identical')
print(f'total    {sum(ok.values()):5d} / {sum(seen.values()):5d} identical ; not compared: {len(kinds) - sum(seen.values())}')
PY
if [[ -d /output ]]; then
    cp ../build/autogen/*.cpp ../build/autogen/kinds.json /output/
    cp ../build/autogen.json /output/verdicts.jsonl
fi
