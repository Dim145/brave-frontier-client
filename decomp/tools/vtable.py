"""Entries of a vtable of libgame.so: vtable.py <libgame.so> <mangled class or _ZTV…>...

    vtable.py /game/libgame.so 15StampSetMstList      (or _ZTV15StampSetMstList)

Prints each slot (offset from the address point of the vtable, after offset-to-top and
typeinfo) and the function it points to.
"""
import struct
import sys

from bfelf import Original

orig = Original(sys.argv[1])
for c in sys.argv[2:]:
    name = c if c.startswith('_ZTV') else '_ZTV' + c
    if name not in orig.sym:
        print(f'== {name}: missing')
        continue
    a, t, _ = orig.sym[name]
    print(f'== {name} @ {a:#x} ({t} bytes); slot = offset from vtable+0x10')
    for o in range(0, t, 8):
        r = orig.reloc.get(a + o)
        if r and r[0] == 'sym':
            target = r[1] + (f'+{r[2]:#x}' if r[2] else '')
        elif r and r[0] == 'adr':
            cc = orig.containing(r[1])
            target = f'{cc[0]}' + (f'+{cc[1]:#x}' if cc[1] else '') if cc else f'{r[1]:#x}'
        else:
            v = struct.unpack('<q', orig.bytes_at(a + o, 8))[0]
            target = f'{v:#x}'
        label = {0: 'offset-to-top', 8: 'typeinfo'}.get(o, f'{o - 0x10:#5x}')
        print(f'  {label:>13}  {target}')
