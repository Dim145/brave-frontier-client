#!/usr/bin/env python3
"""Control of the whole classes (src/classes/). Runs in the image, started by scripts/classes.sh.

Each file is compiled as it is, with the options of tools/options.sh and the headers of
src/classes/include/. Then:
- every function of src/classes/functions.txt is compared with libgame.so, constants included;
- every vtable the files give is compared with the game's, entry by entry;
- the objects are linked together: nothing undefined, no duplicate.
Exit code 0 when only the functions listed in src/classes/different.txt differ.
"""
import collections
import multiprocessing
import os
import subprocess
import sys
import tempfile

sys.path[:0] = [os.path.dirname(os.path.abspath(__file__))]
import compare as C
import constants  # noqa: F401  (makes compare() check the constants)
from bfelf import Original
from elftools.elf.elffile import ELFFile

ROOT = 'src/classes'
GAME = '/game/libgame.so'
NDK = os.environ.get('NDK', '/opt/ndk')
OUT = tempfile.mkdtemp()
SIZES = {w[0]: int(w[1]) for w in map(str.split, open(f'{ROOT}/functions.txt'))}
EXPECTED = {l.split()[0] for l in open(f'{ROOT}/different.txt') if l.strip() and not l.startswith('#')}
ORIG = Original(GAME)
FLAGS = subprocess.run(['bash', '-c', '. tools/options.sh; echo "$CXXFLAGS_DEFAULT"'],
                       capture_output=True, text=True, check=True).stdout.split()


def one(name):
    obj = f'{OUT}/{name[:-4]}.o'
    r = subprocess.run(['clang++', f'-I{ROOT}/include', *FLAGS, '-c', f'{ROOT}/{name}', '-o', obj],
                       capture_output=True, text=True)
    if r.returncode:
        return name, None, r.stderr[:1500]
    ours, seen = C.ObjectFile(obj), {}
    return name, {s.name: C.compare(ORIG, ours, s, seen, False)['status']
                  for s in ours.functions() if s.name in SIZES}, ''


def vtables(objects):
    """(number compared, list of differences)"""
    game = ELFFile(open(GAME, 'rb'))
    dyn = game.get_section_by_name('.dynsym')
    symbols = {s.name: s for s in dyn.iter_symbols()}
    names, slots, count, bad = {}, {}, 0, []
    for s in symbols.values():
        names.setdefault(s['st_value'], set()).add(s.name)
    for r in game.get_section_by_name('.rela.dyn').iter_relocations():
        slots[r['r_offset']] = (dyn.get_symbol(r['r_info_sym']).name if r['r_info_sym'] else '', r['r_addend'])
    for path in objects:
        elf = ELFFile(open(path, 'rb'))
        table = elf.get_section_by_name('.symtab')
        for s in table.iter_symbols():
            if not s.name.startswith('_ZTV') or s['st_shndx'] == 'SHN_UNDEF' or s.name not in symbols:
                continue
            if s.name.startswith('_ZTVNSt6__ndk1'):
                continue  # libc++ template: the game keeps its entries local, without a name
            count += 1
            sec = elf.get_section(s['st_shndx'])
            rela = elf.get_section_by_name('.rela' + sec.name)
            mine = {r['r_offset'] - s['st_value']: table.get_symbol(r['r_info_sym']).name
                    for r in (rela.iter_relocations() if rela else [])}
            theirs = symbols[s.name]
            wrong = s['st_size'] != theirs['st_size']
            for o in range(0, max(s['st_size'], theirs['st_size']), 8):
                x, y = slots.get(theirs['st_value'] + o), mine.get(o)
                if x is None and y is None:
                    continue
                wanted = (names.get(x[1], set()) if not x[0] else {x[0]}) if x else set()
                if y is None or not (y in wanted or y.startswith('_ZThn') and wanted):
                    wrong = True
            if wrong:
                bad.append(f'{os.path.basename(path)} {s.name}')
    return count, bad


def link(objects):
    lib = f'{NDK}/toolchains/llvm/prebuilt/linux-x86_64/sysroot/usr/lib/aarch64-linux-android/21'
    r = subprocess.run(['ld.lld', '-shared', '--no-undefined', '--allow-shlib-undefined', '-o', f'{OUT}/all.so',
                        *objects, GAME, f'{NDK}/sources/cxx-stl/llvm-libc++/libs/arm64-v8a/libc++_shared.so',
                        f'-L{lib}', '-lc', '-lm', '-llog'], capture_output=True, text=True)
    return r.stderr[:1500] if r.returncode else ''


def main():
    files = [f for f in os.listdir(ROOT) if f.endswith('.cpp')]
    files.sort(key=lambda f: -os.path.getsize(f'{ROOT}/{f}'))
    status, failed = {}, 0
    with multiprocessing.get_context('fork').Pool(int(os.environ.get('BF_JOBS', os.cpu_count()))) as pool:
        for name, found, error in pool.imap_unordered(one, files):
            if found is None:
                failed += 1
                print(f'{name}: does not compile\n{error}')
                continue
            status.update(found)
            print(f'{name}: {dict(collections.Counter(found.values()))}', flush=True)
    same = [k for k in SIZES if status.get(k) == 'identical']
    size, total = sum(SIZES[k] for k in same), sum(SIZES.values())
    print(f'{len(files)} files, {failed} not compiled; {len(same)} of {len(SIZES)} functions identical, '
          f'{size} of {total} bytes ({100 * size / total:.1f} %)')
    surprise = [k for k in SIZES if status.get(k) != 'identical' and k not in EXPECTED]
    for k in surprise:
        print(f'unexpected: {status.get(k, "absent")} {SIZES[k]} {k}')
    objects = sorted(f'{OUT}/{f[:-4]}.o' for f in files if os.path.exists(f'{OUT}/{f[:-4]}.o'))
    count, bad = vtables(objects)
    print(f'{count} vtables compared, {len(bad)} different', *bad, sep='\n  ')
    error = link(objects)
    print('link: ' + (error or 'nothing undefined, no duplicate'))
    return 1 if failed or surprise or bad or error else 0


if __name__ == '__main__':
    sys.exit(main())
