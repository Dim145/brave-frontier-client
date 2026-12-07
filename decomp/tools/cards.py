"""Prepares compact work cards for an agent, so that it reads one file per function instead of
exploring with several tools.

    cards.py <libgame.so> <output directory> <mangled name>...
    cards.py <libgame.so> <output directory> --draw <seed> <min>:<max>:<count>...

A card holds: the demangled signature, the annotated disassembly (disas.py), the demangled names of
the called functions, and the other functions of the same class (name and size), which tell the
member layout and the neighbours that may be inlined. --draw picks functions of the game at random
in size bands, among those whose shape no other function shares (the code a script cannot write).
"""
import collections
import contextlib
import io
import os
import random
import re
import subprocess
import sys

import disas
from bfelf import Original
from shapes import game_functions, shape

DONE_BATCHES = '../src'


STRING = 'std::__ndk1::basic_string<char, std::__ndk1::char_traits<char>, std::__ndk1::allocator<char> >'


def short(d):
    """Shorter demangled name: std::string, std:: instead of std::__ndk1::."""
    return d.replace(STRING, 'std::string').replace('std::__ndk1::', 'std::')


def demangle(names):
    out = subprocess.run(['aarch64-linux-android-c++filt'], input='\n'.join(names),
                         capture_output=True, text=True).stdout.split('\n')
    return dict(zip(names, out))


def already_done():
    """Mangled names defined in src/ (earlier batches), read from the sources: skip them."""
    done = set()
    for root, _, files in os.walk(DONE_BATCHES):
        for f in files:
            if f.endswith('.txt'):
                done.update(open(os.path.join(root, f)).read().split())
    return done


def draw(orig, seed, bands):
    funcs = list(game_functions(orig))
    shapes = {}
    counts = collections.Counter()
    for n, _ in funcs:
        a, t, _ = orig.sym[n]
        if 65 <= t <= max(b[1] for b in bands):
            shapes[n] = shape(orig, a, t)
            counts[shapes[n]] += 1
    rng = random.Random(seed)
    chosen = []
    for lo, hi, count in bands:
        pool = sorted(n for n, s in shapes.items() if counts[s] == 1 and lo <= orig.sym[n][1] <= hi)
        chosen += rng.sample(pool, count)
    return chosen


def main():
    lib, out = sys.argv[1], sys.argv[2]
    orig = Original(lib)
    if sys.argv[3] == '--draw':
        seed = int(sys.argv[4])
        bands = [tuple(int(x) for x in b.split(':')) for b in sys.argv[5:]]
        names = draw(orig, seed, bands)
    else:
        names = sys.argv[3:]
    os.makedirs(out, exist_ok=True)
    all_names = demangle([n for n in orig.sym if n.startswith('_Z')])
    by_class = collections.defaultdict(list)
    for n, d in all_names.items():
        head = d.split('(')[0]
        if '::' in head:
            by_class[head.rsplit('::', 1)[0]].append((orig.sym[n][0], orig.sym[n][1], n, d))
    total = 0
    with open(os.path.join(out, 'list.txt'), 'w') as lst:
        for n in names:
            a, t, _ = orig.sym[n]
            total += t
            lst.write(f'{n} {t}\n')
            buf = io.StringIO()
            sys.argv = ['disas.py', lib, n]
            with contextlib.redirect_stdout(buf):
                disas.main()
            text = buf.getvalue()
            called = sorted(set(re.findall(r'(_Z\w+)', text)))
            missing = [c for c in called if c not in all_names]
            all_names.update(demangle(missing) if missing else {})
            # annotations: readable names rather than mangled ones
            text = re.sub(r'_Z\w+', lambda m: short(all_names.get(m.group(), m.group())), text)
            d = all_names.get(n, n)
            cls = d.split('(')[0].rsplit('::', 1)[0] if '::' in d.split('(')[0] else ''
            with open(os.path.join(out, f'{n}.txt'), 'w') as card:
                card.write(f'# {short(d)}\n# {n} : {t} bytes\n\n## Disassembly of the original\n{text}\n')
                if called:
                    card.write('## Called functions (mangled = demangled)\n')
                    card.writelines(f'- {c} = {short(all_names.get(c, c))}\n' for c in called)
                if cls:
                    others = [x for x in by_class[cls] if x[2] != n]
                    near = sorted(sorted(others, key=lambda x: abs(x[0] - a))[:60])
                    card.write(f'\n## Functions of {cls} nearest in address ({len(near)} of {len(others)}; address, size, name)\n')
                    card.writelines(f'- {ca:#x} {ct:5d} {short(cd)}\n' for ca, ct, cn, cd in near)
    print(f'{len(names)} cards, {total} bytes')


if __name__ == '__main__':
    main()
