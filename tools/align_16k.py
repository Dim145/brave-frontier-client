"""Realigns a prebuilt ELF64 AArch64 library for 16 KB pages, without recompiling it.

libgame.so and libc++_shared.so were linked for 4 KB pages. On a device with 16 KB pages
(Android 15 and later), the Android linker rejects a LOAD segment whose offset in the
file is not congruent to its address modulo the page size, and it protects the GNU_RELRO segment
by rounding its end up to the next page: it would make the start of .data read-only.

Three changes, none in the code nor in the in-memory addresses:
  1. zero padding inserted in the file before each misplaced LOAD segment, so that
     p_offset ≡ p_vaddr (mod 16 KB); the offsets of the program and section headers that
     follow are shifted by as much, as well as e_shoff;
  2. p_align of the LOAD segments raised to 16 KB;
  3. end of GNU_RELRO brought down to the lower 16 KB boundary (the rest stays writable:
     slightly less hardening, no effect on how it runs).

Checks before writing: ELF64 little-endian AArch64; two consecutive LOAD segments share
no 16 KB page; GNU_RELRO starts at the start of a writable LOAD segment; afterwards, every
original byte is found at its new place and the padding is made only of zeros. An
already aligned library is left as it is.

  python3 -I tools/align_16k.py <input.so> <output.so>
"""
import struct
import sys

PAGE = 0x4000
PT_LOAD, PT_GNU_RELRO = 1, 0x6474E552
EHDR = struct.Struct('<16sHHIQQQIHHHHHH')
PHDR = struct.Struct('<IIQQQQQQ')
# Fields of a program header (Elf64_Phdr), in the order of PHDR.
P_TYPE, P_FLAGS, P_OFFSET, P_VADDR, P_PADDR, P_FILESZ, P_MEMSZ, P_ALIGN = range(8)
SHDR = struct.Struct('<IIQQQQIIQQ')


def align_down(x: int) -> int:
    return x & ~(PAGE - 1)


def align_up(x: int) -> int:
    return (x + PAGE - 1) & ~(PAGE - 1)


def read(d: bytes):
    e = list(EHDR.unpack_from(d, 0))
    ident, machine = e[0], e[2]
    if ident[:4] != b'\x7fELF' or ident[4] != 2 or ident[5] != 1 or machine != 183:
        raise SystemExit('ELF64 little-endian AArch64 expected, aborting')
    phoff, shoff, phentsize, phnum, shentsize, shnum = e[5], e[6], e[9], e[10], e[11], e[12]
    ph = [list(PHDR.unpack_from(d, phoff + i * phentsize)) for i in range(phnum)]
    sh = [list(SHDR.unpack_from(d, shoff + i * shentsize)) for i in range(shnum)]
    return e, ph, sh


def align(d: bytes) -> tuple[bytes, list[str]]:
    e, ph, sh = read(d)
    notes = []
    loads = sorted((p for p in ph if p[P_TYPE] == PT_LOAD), key=lambda p: p[P_OFFSET])
    if not loads or loads[0][P_OFFSET] != 0:
        raise SystemExit('first LOAD segment at offset 0 expected, aborting')
    for a, b in zip(loads, loads[1:]):
        if align_up(a[P_VADDR] + a[P_MEMSZ]) > align_down(b[P_VADDR]):
            raise SystemExit(f'LOAD segments {a[P_VADDR]:#x} and {b[P_VADDR]:#x} in the same 16 KB page, aborting')

    # 1. Padding: (position in the original file, size).
    insertions, offset = [], 0
    for p in loads:
        missing = (p[P_VADDR] - (p[P_OFFSET] + offset)) % PAGE
        if missing:
            insertions.append((p[P_OFFSET], missing))
            offset += missing

    def relocated(off: int) -> int:
        return off + sum(n for pos, n in insertions if off >= pos)

    new = bytearray()
    start = 0
    for pos, n in insertions:
        new += d[start:pos] + b'\0' * n
        start = pos
        notes.append(f'{n:#x} bytes of padding at offset {pos:#x}')
    new += d[start:]

    # Header offsets; e_phoff stays at the start of the file, before any padding.
    e_phoff, e_shoff = e[5], e[6]
    if insertions and e_phoff >= insertions[0][0]:
        raise SystemExit('program headers after a padding, aborting')
    for p in ph:
        p[P_OFFSET] = relocated(p[P_OFFSET])
        if p[P_TYPE] == PT_LOAD and p[P_ALIGN] < PAGE:
            p[P_ALIGN] = PAGE
    for s in sh:
        if s[1] != 0:  # SHT_NULL keeps 0
            s[4] = relocated(s[4])
    e[6] = relocated(e_shoff)

    # 3. GNU_RELRO.
    for p in ph:
        if p[P_TYPE] != PT_GNU_RELRO:
            continue
        host = [c for c in loads if c[P_VADDR] == p[P_VADDR] and c[P_FLAGS] & 2]
        if not host:
            raise SystemExit('GNU_RELRO not at the start of a writable LOAD segment, aborting')
        end = p[P_VADDR] + p[P_MEMSZ]
        if end % PAGE:
            new_end = align_down(end)
            if new_end <= p[P_VADDR]:
                raise SystemExit('GNU_RELRO too short for a 16 KB page, aborting')
            p[P_FILESZ] = p[P_MEMSZ] = new_end - p[P_VADDR]
            notes.append(f'GNU_RELRO {p[P_VADDR]:#x}-{end:#x} brought down to {new_end:#x}')

    EHDR.pack_into(new, 0, *e)
    for i, p in enumerate(ph):
        PHDR.pack_into(new, e_phoff + i * e[9], *p)
    for i, s in enumerate(sh):
        SHDR.pack_into(new, e[6] + i * e[11], *s)

    # Checks afterwards: the result differs from a copy that is only padded solely in the
    # headers (ELF, program, sections), and every LOAD segment is correctly placed.
    _, ph2, _ = read(bytes(new))
    for p in ph2:
        if p[P_TYPE] == PT_LOAD and ((p[P_OFFSET] - p[P_VADDR]) % PAGE or p[P_ALIGN] < PAGE):
            raise SystemExit('LOAD segment still misaligned, aborting')
        if p[P_TYPE] == PT_GNU_RELRO and (p[P_VADDR] + p[P_MEMSZ]) % PAGE:
            raise SystemExit('end of GNU_RELRO still off a 16 KB boundary, aborting')
        if p[P_PADDR] != p[P_VADDR] and p[P_TYPE] in (PT_LOAD, PT_GNU_RELRO):
            raise SystemExit('p_paddr modified, aborting')
    marker = bytearray(new)
    copy = bytearray()
    start = 0
    for pos, n in insertions:
        copy += d[start:pos] + b'\0' * n
        start = pos
    copy += d[start:]
    for a, n in ((0, EHDR.size), (e_phoff, len(ph) * e[9]), (e[6], len(sh) * e[11])):
        marker[a:a + n] = copy[a:a + n] = b'\0' * n
    if marker != copy:
        raise SystemExit('bytes changed outside the headers, aborting')
    return bytes(new), notes


def main() -> int:
    input, output = sys.argv[1], sys.argv[2]
    d = open(input, 'rb').read()
    _, ph, _ = read(d)
    already = all((p[P_OFFSET] - p[P_VADDR]) % PAGE == 0 and p[P_ALIGN] >= PAGE for p in ph if p[P_TYPE] == PT_LOAD) and all(
        (p[P_VADDR] + p[P_MEMSZ]) % PAGE == 0 for p in ph if p[P_TYPE] == PT_GNU_RELRO)
    if already:
        open(output, 'wb').write(d)
        print(f'  {input}: already aligned on 16 KB')
        return 0
    new, notes = align(d)
    open(output, 'wb').write(new)
    for n in notes:
        print(f'  {input.rsplit("/", 1)[-1]}: {n}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
