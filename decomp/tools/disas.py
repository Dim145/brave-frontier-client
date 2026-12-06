"""Disassembles functions of libgame.so, with named targets (calls, GOT, symbols, strings).

    disas.py <libgame.so> <mangled name | 0xaddress[:size]>...
"""
import re
import struct
import sys

from capstone import CS_ARCH_ARM64, CS_MODE_ARM, Cs

from bfelf import Original, branch_target, is_adrp, is_branch, lo12, page_adrp

md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)
md.detail = True


def scale(mnemo, ops, word):
    if mnemo == 'add':
        return 0
    size = word >> 30
    if (word >> 26) & 1:                     # SIMD / floating point
        if size == 0 and (word >> 23) & 1:
            return 4
    return size


def main():
    orig = Original(sys.argv[1])
    for target in sys.argv[2:]:
        if target.startswith('0x'):
            a, _, t = target.partition(':')
            a = int(a, 16)
            t = int(t, 16) if t else 0x100
            c = orig.containing(a)
            name = f'{c[0]}+{c[1]:#x}' if c else target
        else:
            if target not in orig.sym:
                print(f'== {target}: not in libgame.so')
                continue
            a, t, _ = orig.sym[target]
            name = target
        print(f'== {name} @ {a:#x} ({t} bytes, {t // 4} instructions)')
        code = orig.bytes_at(a, t)
        pages = {}
        for i in md.disasm(code, a):
            word = struct.unpack_from('<I', code, i.address - a)[0]
            note = ''
            if is_branch(word):
                d = branch_target(word, i.address)
                n = orig.name_code(d)
                if n:
                    note = n[1]
                elif a <= d < a + t:
                    note = f'+{d - a:#x}'
                else:
                    c = orig.containing(d)
                    note = f'{c[0]}+{c[1]:#x}' if c else f'unnamed function {d:#x}'
            elif is_adrp(word):
                pages[word & 31] = page_adrp(word, i.address)
            elif i.mnemonic in ('add', 'ldr', 'str', 'ldrb', 'ldrh', 'ldrsw', 'strb', 'strh') and (
                    '#' in i.op_str or i.op_str.endswith(']')):
                rn = (word >> 5) & 31
                if rn in pages and ((word >> 24) & 0x3B) in (0x11, 0x39):
                    adr = pages[rn] + lo12(word, scale(i.mnemonic, i.op_str, word))
                    if i.mnemonic.startswith('ldr') and orig.reloc.get(adr):
                        r = orig.reloc[adr]
                        note = f'GOT -> {r[1]}' if r[0] == 'sym' else f'GOT -> local {r[1]:#x}'
                    else:
                        x = orig.name_data(adr)
                        if x:
                            note = f'"{x[1][:60]}"' if x[0] == 'string' else f'{x[1]}+{x[2]:#x}'
                        else:
                            note = f'{adr:#x}'
            # an overwritten register no longer holds the page of an adrp
            if not is_adrp(word):
                for r in i.regs_access()[1]:
                    reg_name = i.reg_name(r)
                    if reg_name and reg_name[0] in 'xw' and reg_name[1:].isdigit():
                        pages.pop(int(reg_name[1:]), None)
            print(f'  {i.address - a:5x}  {i.mnemonic:8s}{i.op_str:40s}' + (f' ; {note}' if note else ''))


if __name__ == '__main__':
    main()
