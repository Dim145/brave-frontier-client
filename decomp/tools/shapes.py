"""Groups the game's own functions by "shape" (normalised instruction sequence) to see how many are
regular enough to be written by a script instead of an agent.

    shapes.py <libgame.so> [--min-size N] [--max-size N] [--top N]

A shape keeps the mnemonics and registers and replaces immediates and branch targets with
placeholders: every getter of a 32-bit member is `ldr w0, [x0, #I] ; ret`, whatever the offset.
"""
import argparse
import collections
import re
import subprocess

from capstone import CS_ARCH_ARM64, CS_MODE_ARM, Cs

from bfelf import Original, branch_target, is_branch

md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)

LIBRARY_PREFIXES = ('std::', 'cocos2d::', 'CocosDenshion::', 'Json::', 'CSJson::', 'TiXml', 'km')


def game_functions(orig):
    """Mangled C++ names of the game (not libc++, cocos2d-x, C libraries, thunks or D0)."""
    names = [n for n, (a, t, typ) in orig.sym.items() if typ == 'STT_FUNC' and n.startswith('_Z')
             and not n.startswith(('_ZTh', '_ZTv')) and t > 0]
    out = subprocess.run(['aarch64-linux-android-c++filt'], input='\n'.join(names),
                         capture_output=True, text=True).stdout.split('\n')
    seen = set()
    for n, d in zip(names, out):
        a = orig.sym[n][0]
        if a in seen or n.endswith('D0Ev'):
            continue
        head = d.split('(')[0]
        if head.startswith(LIBRARY_PREFIXES) or 'std::__ndk1' in head.split('::')[0]:
            continue
        seen.add(a)
        yield n, d


def shape(orig, address, size):
    code = orig.bytes_at(address, size)
    parts = []
    for i in md.disasm(code, address):
        op = i.op_str
        word = int.from_bytes(code[i.address - address:i.address - address + 4], 'little')
        if is_branch(word):
            target = branch_target(word, i.address)
            op = 'SELF' if address <= target < address + size else 'SYM'
        else:
            op = re.sub(r'#-?0x[0-9a-f]+|#-?\d+(\.\d+)?(e[+-]?\d+)?', '#I', op)
        parts.append(f'{i.mnemonic} {op}'.strip())
    return ' ; '.join(parts)


def main():
    p = argparse.ArgumentParser()
    p.add_argument('lib')
    p.add_argument('--min-size', type=int, default=1)
    p.add_argument('--max-size', type=int, default=64)
    p.add_argument('--top', type=int, default=40)
    args = p.parse_args()
    orig = Original(args.lib)
    count, size_by = collections.Counter(), collections.Counter()
    total_n = total_b = 0
    for n, _d in game_functions(orig):
        a, t, _ = orig.sym[n]
        if t > args.max_size or t < args.min_size:
            continue
        s = shape(orig, a, t)
        count[s] += 1
        size_by[s] += t
        total_n += 1
        total_b += t
    print(f'game functions {args.min_size}..{args.max_size} B: {total_n} ({total_b / 1e6:.2f} MB), {len(count)} shapes')
    for k in (2, 5, 20):
        n = sum(c for s, c in count.items() if c >= k)
        b = sum(size_by[s] for s, c in count.items() if c >= k)
        print(f'  in shapes shared by >= {k:2d} functions: {n} functions ({100 * n / total_n:.1f} %), '
              f'{b / 1e6:.2f} MB ({100 * b / total_b:.1f} %)')
    cumulative = 0
    for i, (s, n) in enumerate(count.most_common(args.top), 1):
        cumulative += n
        print(f'{i:3d} {n:6d} {100 * cumulative / total_n:5.1f} %  {s}')


if __name__ == '__main__':
    main()
