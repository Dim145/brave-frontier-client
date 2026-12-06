"""Functions of libgame.so whose mangled name matches an expression: address, size, name.

    inventory.py <libgame.so> <regex> [--csv]
"""
import re
import sys

from bfelf import Original

orig = Original(sys.argv[1])
pattern = re.compile(sys.argv[2])
lines = sorted((v[0], v[1], n) for n, v in orig.sym.items() if v[2] == 'STT_FUNC' and pattern.search(n))
for a, t, n in lines:
    print(f'{a:#x},{t},{n}' if '--csv' in sys.argv else f'{a:#10x} {t:6d}  {n}')
print(f'-- {len(lines)} functions, {sum(t for _, t, _ in lines)} bytes', file=sys.stderr)
