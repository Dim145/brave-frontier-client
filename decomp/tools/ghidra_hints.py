"""Prepares the Ghidra export without analysis: for each listed function, the functions it calls
(address, name, does not return) and the string literals it reads. Ghidra creates these functions and these
strings before decompiling, so that the pseudo-code names them.

    ghidra_hints.py <libgame.so> <symbol>... > hints.txt
"""
import struct
import sys

from capstone import CS_ARCH_ARM64, CS_MODE_ARM, Cs

from bfelf import Original, branch_target, is_adrp, is_branch, lo12, page_adrp

NO_RETURN = ('abort', '__stack_chk_fail', '__cxa_throw', '__cxa_rethrow', '_Unwind_Resume', 'exit',
               '_exit', '__assert2', '__cxa_bad_cast', '__cxa_bad_typeid', '__cxa_pure_virtual')

orig = Original(sys.argv[1])
md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)
seen = set()
for name in sys.argv[2:]:
    if name not in orig.sym:
        continue
    a, t, _ = orig.sym[name]
    code = orig.bytes_at(a, t)
    pages = {}
    for o in range(0, t, 4):
        word = struct.unpack_from('<I', code, o)[0]
        pc = a + o
        if is_branch(word):
            d = branch_target(word, pc)
            if a <= d < a + t or d in seen:
                continue
            n = orig.name_code(d)
            if n:
                seen.add(d)
                sr = 1 if n[1] in NO_RETURN or n[1].startswith('_ZNKSt6__ndk120__vector_base_common') else 0
                print(f'F {d:x} {n[1]} {sr}')
        elif is_adrp(word):
            pages[word & 31] = page_adrp(word, pc)
        elif (word >> 22) & 0x3FF in (0x244, 0x244 | 0x200) and ((word >> 5) & 31) in pages:  # add xd, xn, #imm
            adr = pages[(word >> 5) & 31] + lo12(word, 0)
            if adr not in seen and orig.string(adr) is not None and not orig.containing(adr):
                seen.add(adr)
                print(f'S {adr:x}')
