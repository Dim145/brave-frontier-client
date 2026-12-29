"""Makes compare.py also check the content of local constants. Import it before calling compare().

compare.py checks that an address field designates the same place. Two cases need more:
- a constant int array that ends with 0 ({1, 2, 0}): clang puts it in .rodata.str4.4, a section of
  wide strings, which compare.py reads as bytes. The whole wide string is compared here, final zero
  included;
- jump tables, arrays and numbers: their bytes are compared with the game's, not only their address.
"""
import re

import compare as C

_resolve = C.resolve


def _wide(obj, typ, target, local, sh):
    """Size of the elements when the target is a section of wide strings, else None."""
    if not local or typ == 312:
        return None
    m = re.match(r'\.rodata\.str([24])\.', target or '')
    if m:
        return int(m[1])
    if sh is not None:
        sec = obj.elf.get_section(sh)
        if sec['sh_flags'] & 0x20 and sec['sh_entsize'] in (2, 4):
            return sec['sh_entsize']
    return None


def _chunk(obj, target, addend, sh):
    """Bytes of the constant our object refers to, or None when there is nothing to compare."""
    sec = obj.elf.get_section(sh)
    if sec['sh_type'] != 'SHT_PROGBITS' or not sec['sh_flags'] & 2 or sec['sh_flags'] & 4:
        return None
    data = sec.data()
    sym = next((s for s in obj.syms if s.name and s.name == target and s['st_shndx'] == sh), None)
    start = addend + (sym['st_value'] if sym else 0)
    if sym and sym['st_size']:
        end = sym['st_value'] + sym['st_size']
    elif sec['sh_flags'] & 0x10 and sec['sh_entsize']:
        end = start + sec['sh_entsize']
    else:
        marks = {r[2] for t in obj.relocs.values() for r in t.values() if r[4] == sh and r[1] == sec.name}
        marks |= {s['st_value'] for s in obj.syms if s['st_shndx'] == sh and s['st_info']['type'] == 'STT_OBJECT'}
        end = min([m for m in marks if m > start] + [len(data)])
    if any(start <= o < end for o in obj.relocs.get(sh, {})):
        return None  # a table of pointers
    return data[start:end]


def resolve(orig, obj, adr, typ, target, addend, local, sh, addrs):
    width = _wide(obj, typ, target, local, sh)
    if width:
        data = obj.elf.get_section(sh).data()
        end = addend
        while end < len(data) and any(data[end:end + width]):
            end += width
        ours = data[addend:end + width]
        theirs = bytes(orig.bytes_at(adr, len(ours)))
        return ours == theirs, f'wide constant {ours.hex()}' + ('' if ours == theirs else f' / original: {theirs.hex()}')
    good, note = _resolve(orig, obj, adr, typ, target, addend, local, sh, addrs)
    if not good or not local or typ == 312 or sh is None or note.startswith('"'):
        return good, note
    ours = _chunk(obj, target, addend, sh)
    if not ours:
        return good, note
    theirs = orig.bytes_at(adr, len(ours)) or b''
    k = next((i for i in range(len(ours)) if i >= len(theirs) or ours[i] != theirs[i]), None)
    if k is None or len(ours) - k < 8 and not any(ours[k:]):
        return True, note  # same bytes, or only the end padding differs
    return False, f'constant data differs at byte {k} of {len(ours)}'


C.resolve = resolve
