"""Compares the functions of recompiled objects (.o) with those of libgame.so, instruction by instruction.

    compare.py <libgame.so> <object.o>... [--sym NAME]... [--diff] [--json FILE]

A function of the object is compared with the function of the same name (mangled C++ symbol) in the library.
The address fields that the linker fills in (relocations of the object) are not compared as
bytes but by what they refer to: same called function (directly or through the PLT), same GOT
entry, same symbol and same offset, same string. A target unnamed on both sides (static
function, local variable) must stay the same from one use to the next.

Verdicts:
  identical   same bytes apart from addresses, and each address refers to the same thing;
  different   at least one instruction differs (the count is given), or the size;
  absent      the object's symbol does not exist in libgame.so (name or signature to review).
For a differing function, the "similarity" compares the aligned mnemonic sequences (without
addresses or registers): a moved block counts many differences, but keeps a high similarity.
"""
import argparse
import difflib
import json
import struct
import sys

from capstone import CS_ARCH_ARM64, CS_MODE_ARM, Cs
from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection

from bfelf import Original, branch_target, is_adrp, lo12, page_adrp, sext, object_symbols

BRANCHES = {282, 283}                     # JUMP26, CALL26
PAGES = {275, 276, 311}                   # ADR_PREL_PG_HI21(_NC), ADR_GOT_PAGE
LO12 = {277: 0, 278: 0, 284: 1, 285: 2, 286: 3, 299: 4, 312: 3}   # ADD/LDST*_ABS_LO12_NC, LD64_GOT_LO12_NC
MASKS = {282: 0x03FFFFFF, 283: 0x03FFFFFF, 275: 0x60FFFFE0, 276: 0x60FFFFE0, 311: 0x60FFFFE0,
           274: 0x60FFFFE0, 273: 0x00FFFFE0, 280: 0x00FFFFE0, 279: 0x0007FFE0}
for _t in LO12:
    MASKS[_t] = 0x003FFC00

md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)


def disas(word, pc):
    for i in md.disasm(struct.pack('<I', word), pc):
        return f'{i.mnemonic} {i.op_str}'.strip()
    return f'.word {word:#010x}'


class ObjectFile:
    def __init__(self, path):
        self.path = path
        self.f = open(path, 'rb')
        self.elf = ELFFile(self.f)
        self.syms = object_symbols(self.elf)
        self.relocs = {}          # section index -> {offset: (type, name, addend, local, target_section)}
        for sec in self.elf.iter_sections():
            if not isinstance(sec, RelocationSection) or sec['sh_type'] != 'SHT_RELA':
                continue
            target = sec['sh_info']
            tab = {}
            for r in sec.iter_relocations():
                s = self.syms[r['r_info_sym']]
                if s['st_info']['type'] == 'STT_SECTION':
                    name = self.elf.get_section(s['st_shndx']).name
                    tab[r['r_offset']] = (r['r_info_type'], name, r['r_addend'], True, s['st_shndx'])
                else:
                    local = s['st_info']['bind'] == 'STB_LOCAL'
                    tab[r['r_offset']] = (r['r_info_type'], s.name, r['r_addend'], local,
                                          s['st_shndx'] if isinstance(s['st_shndx'], int) else None)
            self.relocs[target] = tab

    def functions(self):
        for s in self.syms:
            if s['st_info']['type'] == 'STT_FUNC' and isinstance(s['st_shndx'], int) and s['st_size']:
                yield s

    def bytes_at(self, s):
        sec = self.elf.get_section(s['st_shndx'])
        return sec.data()[s['st_value']:s['st_value'] + s['st_size']]

    def string(self, shndx, offset):
        d = self.elf.get_section(shndx).data()
        z = d.find(b'\0', offset)
        return d[offset:z].decode('utf-8', 'replace') if z >= 0 else None


def compare(orig, obj, s, local_addrs, with_diff):
    name = s.name
    a, t, _ = orig.sym[name]
    mine = obj.bytes_at(s)
    theirs = orig.bytes_at(a, t)
    base = s['st_value']
    rel = obj.relocs.get(s['st_shndx'], {})
    n = max(len(mine), len(theirs)) // 4
    diffs, notes, lines = 0, [], []
    for k in range(n):
        o = k * 4
        m = struct.unpack_from('<I', mine, o)[0] if o + 4 <= len(mine) else None
        l = struct.unpack_from('<I', theirs, o)[0] if o + 4 <= len(theirs) else None
        pc = a + o
        note = ''
        good = m is not None and l is not None
        r = rel.get(base + o)
        if good and r:
            typ, target, addend, local, shtarget = r
            mask = MASKS.get(typ, 0)
            if (m & ~mask) != (l & ~mask):
                good = False
            elif typ in BRANCHES:
                dest = branch_target(l, pc)
                found = orig.name_code(dest)
                if local:
                    key = (obj.path, target, addend)
                    good = local_addrs.setdefault(key, dest) == dest
                    note = f'-> {target} (local, {dest:#x})'
                elif found is None and target not in orig.sym:
                    # instantiation unnamed in the original (inline function kept local, such as an
                    # operator+ of std::string): same rule as a local target
                    key = (obj.path, target, addend)
                    good = local_addrs.setdefault(key, dest) == dest
                    note = f'-> {target} (unnamed in the original, {dest:#x})'
                else:
                    good = found is not None and found[1] == target
                    note = f'-> {target}' + ('' if good else f' / original: {found[1] if found else hex(dest)}')
            elif typ in LO12:
                # matching adrp: the preceding page relocation that refers to the same thing
                page_off = None
                for po in range(base + o - 4, base - 4, -4):
                    pr = rel.get(po)
                    if pr and pr[0] in PAGES and pr[1] == target and pr[2] == addend:
                        page_off = po - base
                        break
                lp = struct.unpack_from('<I', theirs, page_off)[0] if page_off is not None and page_off + 4 <= len(theirs) else None
                if lp is None or not is_adrp(lp):
                    good = False
                    note = f'{target}+{addend:#x}: matching adrp not found'
                else:
                    adr = page_adrp(lp, a + page_off) + lo12(l, LO12[typ])
                    good, note = resolve(orig, obj, adr, typ, target, addend, local, shtarget, local_addrs)
            elif typ in PAGES:
                note = f'page of {target}+{addend:#x}'
            else:
                # target not resolved (ADR_PREL_LO21, LD_PREL_LO19, CONDBR19, TSTBR14…): it may
                # differ, so the instruction is not counted as identical
                good = False
                note = f'relocation {typ} to {target} (not checked)'
        elif good:
            good = m == l
        if not good:
            diffs += 1
        if with_diff:
            left = disas(m, pc) if m is not None else ''
            right = disas(l, pc) if l is not None else ''
            lines.append(f'{"  " if good else "! "}{o:5x}  {left:44.44s} | {right:44.44s} {note}')
    status = 'identical' if diffs == 0 and len(mine) == len(theirs) else 'different'
    if len(mine) != len(theirs):
        notes.append(f'size {len(mine)} instead of {t}')
    if status != 'identical':
        # closeness: aligned mnemonic sequences, without the addresses or the stack offsets
        a_m = [i.mnemonic for i in md.disasm(mine, 0)]
        a_l = [i.mnemonic for i in md.disasm(theirs, 0)]
        sm = difflib.SequenceMatcher(None, a_m, a_l, autojunk=False)
        notes.append(f'similarity {100 * sm.ratio():.1f}%')
    return {'sym': name, 'status': status, 'diffs': diffs, 'instructions': t // 4,
            'size': t, 'object_size': len(mine), 'notes': notes, 'diff': lines}


def resolve(orig, obj, adr, typ, target, addend, local, shtarget, local_addrs):
    if typ == 312:  # GOT slot
        r = orig.reloc.get(adr)
        if r and r[0] == 'sym':
            return r[1] == target and r[2] == 0, f'GOT {target}' + ('' if r[1] == target else f' / original: {r[1]}')
        if r and r[0] == 'adr' and local:
            key = (obj.path, target, addend)
            return local_addrs.setdefault(key, r[1]) == r[1], f'GOT {target} (local)'
        return False, f'GOT {target} / original: {adr:#x} without relocation'
    if local:
        if target.startswith('.rodata.str') or target.startswith('.rodata.') and shtarget is not None \
                and obj.elf.get_section(shtarget)['sh_flags'] & 0x20:  # SHF_STRINGS
            s_obj = obj.string(shtarget, addend)
            s_orig = orig.string(adr)
            return s_obj == s_orig, f'"{s_obj[:40] if s_obj else s_obj}"' + ('' if s_obj == s_orig else f' / original: {s_orig!r:.40}')
        key = (obj.path, target, addend)
        return local_addrs.setdefault(key, adr) == adr, f'{target}+{addend:#x} (local, {adr:#x})'
    c = orig.containing(adr)
    if c:
        return c == (target, addend), f'{target}+{addend:#x}' + ('' if c == (target, addend) else f' / original: {c[0]}+{c[1]:#x}')
    return False, f'{target}+{addend:#x} / original: {adr:#x} without symbol'


def main():
    p = argparse.ArgumentParser()
    p.add_argument('lib')
    p.add_argument('objects', nargs='+')
    p.add_argument('--sym', action='append', default=[])
    p.add_argument('--diff', action='store_true', help='show the side-by-side disassembly of the differing functions')
    p.add_argument('--all', action='store_true', help='also show the diff of the identical functions')
    p.add_argument('--compact', action='store_true', help='with --diff: only the differing lines and 2 lines around them')
    p.add_argument('--json')
    a = p.parse_args()
    orig = Original(a.lib)
    local_addrs, results = {}, []
    for path in a.objects:
        obj = ObjectFile(path)
        for s in obj.functions():
            if a.sym and s.name not in a.sym:
                continue
            if s.name not in orig.sym:
                if s['st_info']['bind'] != 'STB_LOCAL':
                    results.append({'sym': s.name, 'status': 'absent', 'object': path,
                                      'weak': s['st_info']['bind'] == 'STB_WEAK'})
                continue
            res = compare(orig, obj, s, local_addrs, a.diff)
            res['object'] = path
            res['weak'] = s['st_info']['bind'] == 'STB_WEAK'
            results.append(res)
    for r in results:
        weak = ' (weak)' if r.get('weak') else ''
        if r['status'] == 'absent':
            print(f'absent     {r["sym"]}{weak}')
            continue
        detail = f'{r["instructions"]} instr.' if r['status'] == 'identical' else \
            f'{r["diffs"]} differences out of {r["instructions"]} instr.' + (' ; ' + ', '.join(r['notes']) if r['notes'] else '')
        print(f'{r["status"]:10s} {r["sym"]}{weak} : {detail}')
        if r['diff'] and (a.all or r['status'] != 'identical'):
            lines = r['diff']
            if a.compact:
                bad = [i for i, x in enumerate(lines) if x.startswith('!')]
                keep = sorted({j for i in bad for j in range(max(0, i - 2), min(len(lines), i + 3))})
                out, last = [], -1
                for j in keep:
                    if j != last + 1:
                        out.append('   ...')
                    out.append(lines[j])
                    last = j
                lines = out
            print('\n'.join(lines))
    for s in a.sym:
        if not any(r['sym'] == s for r in results):
            print(f'missing    {s}: not in the objects')
    if a.json:
        with open(a.json, 'w') as f:
            for r in results:
                r.pop('diff', None)
                f.write(json.dumps(r, ensure_ascii=False) + '\n')
    counted = [r for r in results if not r.get('weak')]
    ok = sum(r['status'] == 'identical' for r in counted)
    print(f'-- {ok}/{len(counted)} identical functions (excluding weak functions)')
    missing = [s for s in a.sym if not any(r['sym'] == s for r in results)]
    # nothing compared, or a requested symbol missing: failure, not success
    sys.exit(0 if results and not missing and ok == len(counted) else 1)


if __name__ == '__main__':
    main()
