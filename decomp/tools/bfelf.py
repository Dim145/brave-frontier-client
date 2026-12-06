"""Reading of libgame.so (arm64) for the decompilation: symbols, PLT, GOT, strings, decoding of the
address fields of instructions. Shared by disas.py and compare.py."""
import bisect
import hashlib
import os
import pickle
import struct

from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection
from elftools.elf.sections import SymbolTableSection

R_ABS64, R_GLOB_DAT, R_JUMP_SLOT, R_RELATIVE = 257, 1025, 1026, 1027


def sext(v, bits):
    return v - (1 << bits) if v & (1 << (bits - 1)) else v


def branch_target(ins, pc):
    """b / bl: absolute target."""
    return pc + sext(ins & 0x3FFFFFF, 26) * 4


def is_branch(ins):
    return (ins & 0x7C000000) == 0x14000000


def is_adrp(ins):
    return (ins & 0x9F000000) == 0x90000000


def page_adrp(ins, pc):
    imm = ((ins >> 5) & 0x7FFFF) << 2 | (ins >> 29) & 3
    return (pc & ~0xFFF) + (sext(imm, 21) << 12)


def lo12(ins, scale):
    """add (imm12) or ldr/str (unsigned imm12, multiplied by the access size)."""
    return ((ins >> 10) & 0xFFF) << scale


class Original:
    """The original library: addresses to names, and reading of its content."""

    def __init__(self, path):
        self.f = open(path, 'rb')
        self.data = self.f.read()
        cache = None
        if os.path.isdir('/cache'):
            # keyed on the library and on this file: a change to the indexing code starts a new index
            with open(__file__, 'rb') as source:
                key = hashlib.sha256(self.data + source.read()).hexdigest()[:16]
            cache = '/cache/index-' + key + '.pickle'
            if os.path.exists(cache):
                with open(cache, 'rb') as f:
                    self.__dict__.update(pickle.load(f))
                self._plt_names = {}
                return
        self._index()
        if cache:
            state = {k: v for k, v in self.__dict__.items() if k not in ('f', 'data', 'elf', '_plt_names')}
            with open(cache + '.tmp', 'wb') as f:
                pickle.dump(state, f)
            os.replace(cache + '.tmp', cache)

    def _index(self):
        self.elf = ELFFile(self.f)
        self.segments = [(s['p_vaddr'], s['p_offset'], s['p_filesz'])
                         for s in self.elf.iter_segments() if s['p_type'] == 'PT_LOAD']
        self.sym = {}           # name -> (address, size, type)
        objects = []             # (address, size, name) to find the symbol that contains an address
        dynsym = self.elf.get_section_by_name('.dynsym')
        self.dyn_names = [s.name for s in dynsym.iter_symbols()]
        for s in dynsym.iter_symbols():
            if s['st_value'] and s['st_shndx'] != 'SHN_UNDEF':
                self.sym[s.name] = (s['st_value'], s['st_size'], s['st_info']['type'])
                objects.append((s['st_value'], s['st_size'], s.name))
        objects.sort()
        self.objects = objects
        self.object_addrs = [o[0] for o in objects]
        # dynamic relocations: slot -> name (GOT, JUMP_SLOT) or local address (RELATIVE)
        self.reloc = {}
        for name in ('.rela.dyn', '.rela.plt'):
            sec = self.elf.get_section_by_name(name)
            if not isinstance(sec, RelocationSection):
                continue
            for r in sec.iter_relocations():
                t = r['r_info_type']
                if t in (R_GLOB_DAT, R_JUMP_SLOT, R_ABS64):
                    self.reloc[r['r_offset']] = ('sym', self.dyn_names[r['r_info_sym']], r['r_addend'])
                elif t == R_RELATIVE:
                    self.reloc[r['r_offset']] = ('adr', r['r_addend'], 0)
        plt = self.elf.get_section_by_name('.plt')
        self.plt = (plt['sh_addr'], plt['sh_addr'] + plt['sh_size']) if plt else (0, 0)
        self._plt_names = {}

    def bytes_at(self, address, size):
        for va, off, fsz in self.segments:
            if va <= address and address + size <= va + fsz:
                o = off + address - va
                return self.data[o:o + size]
        return None

    def word(self, address):
        return struct.unpack('<I', self.bytes_at(address, 4))[0]

    def plt_name(self, address):
        """PLT stub (adrp x16; ldr x17,[x16,#lo]; add; br x17) -> name of the called symbol."""
        if address in self._plt_names:
            return self._plt_names[address]
        name = None
        i0, i1 = self.word(address), self.word(address + 4)
        if is_adrp(i0):
            slot = page_adrp(i0, address) + lo12(i1, 3)
            r = self.reloc.get(slot)
            if r and r[0] == 'sym':
                name = r[1]
        self._plt_names[address] = name
        return name

    def containing(self, address):
        """(name, offset) of the symbol that contains the address, otherwise None."""
        i = bisect.bisect_right(self.object_addrs, address) - 1
        for j in range(i, max(i - 16, -1), -1):
            a, t, n = self.objects[j]
            if a == address or a <= address < a + t:
                return n, address - a
        return None

    def name_code(self, address):
        """Name of a branch target: symbol, PLT stub, or None (unnamed function)."""
        if self.plt[0] <= address < self.plt[1]:
            n = self.plt_name(address)
            return ('plt', n) if n else None
        c = self.containing(address)
        if c and c[1] == 0:
            return ('sym', c[0])
        return None

    def name_data(self, address):
        """What a data address refers to: GOT slot, symbol+offset, string, or nothing."""
        r = self.reloc.get(address)
        if r:
            if r[0] == 'sym':
                return ('got', r[1], r[2])
            c = self.containing(r[1])
            return ('got-local', c[0] if c else hex(r[1]), c[1] if c else 0)
        c = self.containing(address)
        if c:
            return ('sym', c[0], c[1])
        s = self.string(address)
        if s is not None:
            return ('string', s, 0)
        return None

    def string(self, address, max_len=400):
        b = self.bytes_at(address, 1)
        if b is None:
            return None
        o = None
        for va, off, fsz in self.segments:
            if va <= address < va + fsz:
                o = off + address - va
        z = self.data.find(b'\0', o, o + max_len)
        if z < 0:
            return None
        raw = self.data[o:z]
        try:
            text = raw.decode('utf-8')
        except UnicodeDecodeError:
            return None
        if all(c >= ' ' or c in '\t\n\r' for c in text):
            return text
        return None


def object_symbols(elf):
    tab = elf.get_section_by_name('.symtab')
    return list(tab.iter_symbols()) if isinstance(tab, SymbolTableSection) else []
