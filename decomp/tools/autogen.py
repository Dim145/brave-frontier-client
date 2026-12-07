"""Writes the game's trivial functions (accessors, empty bodies, std::string getters and setters)
by rule, without an agent, one .cpp per class, for verify-internal / compare.py to judge.

    autogen.py <libgame.so> <output directory> [--classes N] [--seed S]

Each shape of tools/shapes.py that a rule knows becomes a C++ body; the class gets a layout with
the members at the offsets read in the instructions (padding in between). A class whose members
conflict (same bytes read as two types) loses the conflicting functions. kinds.json maps each
symbol to its rule.
"""
import argparse
import collections
import json
import os
import random
import re
import subprocess

from capstone import CS_ARCH_ARM64, CS_MODE_ARM, Cs

from bfelf import Original, branch_target, is_branch
from shapes import game_functions, shape

md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)

STRING = 'std::__ndk1::basic_string<char, std::__ndk1::char_traits<char>, std::__ndk1::allocator<char> >'
STRING_COPY_PREFIX = '_ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE'
STRING_SET = ('add x0, x0, #I ; cmp x0, x1 ; b.eq #I ; stp x29, x30, [sp, #I]! ; mov x29, sp ; ldrb w8, [x1] ; '
              'ldp x10, x9, [x1, #I] ; lsr x11, x8, #I ; tst w8, #I ; csinc x1, x9, x1, ne ; csel x2, x11, x10, eq ; '
              'bl SYM ; ldp x29, x30, [sp], #I ; ret')
BUILTIN = {'int', 'unsigned int', 'float', 'double', 'bool', 'char', 'signed char', 'unsigned char', 'short',
           'unsigned short', 'long', 'unsigned long', 'long long', 'unsigned long long'}
NAMESPACES = ('cocos2d::extension::', 'cocos2d::', 'CocosDenshion::')
SIZE = {'int': 4, 'float': 4, 'double': 8, 'bool': 1, 'ptr': 8, 'string': 24, 'char': 1}

# shape -> (kind, member type or None)
RULES = {
    'ldr w0, [x0, #I] ; ret': ('get', 'int'), 'ldr w0, [x0] ; ret': ('get', 'int'),
    'ldr x0, [x0, #I] ; ret': ('get', 'ptr'), 'ldrb w0, [x0, #I] ; ret': ('get', 'bool'),
    'ldr s0, [x0, #I] ; ret': ('get', 'float'), 'ldr d0, [x0, #I] ; ret': ('get', 'double'),
    'str w1, [x0, #I] ; ret': ('set', 'int'), 'str x1, [x0, #I] ; ret': ('set', 'ptr'),
    'str s0, [x0, #I] ; ret': ('set', 'float'), 'str d0, [x0, #I] ; ret': ('set', 'double'),
    'and w8, w1, #I ; strb w8, [x0, #I] ; ret': ('set', 'bool'), 'strb w1, [x0, #I] ; ret': ('set', 'char'),
    'ret': ('empty', None),
    'mov w0, #I ; ret': ('const', None), 'mov w0, wzr ; ret': ('const', None),
    'add x1, x0, #I ; mov x0, x8 ; b SYM': ('strget', 'string'),
    STRING_SET: ('strset', 'string'),
}

USED_STEMS = set()


def split_params(s):
    out, depth, cur = [], 0, ''
    for ch in s:
        if ch in '<(':
            depth += 1
        elif ch in '>)':
            depth -= 1
        if ch == ',' and depth == 0:
            out.append(cur.strip())
            cur = ''
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


def parse(demangled):
    """'Foo::bar(int, Baz*) const' -> ('Foo', 'bar', ['int', 'Baz*'], True) or None."""
    m = re.fullmatch(r'(.+?)\((.*)\)( const)?', demangled)
    if not m or '<' in m.group(1) or 'operator' in m.group(1):
        return None
    path = m.group(1).split('::')
    if len(path) != 2:
        return None
    params = [] if m.group(2) in ('', 'void') else split_params(m.group(2))
    return path[0], path[1], params, bool(m.group(3))


def c_type(t, cls, decls):
    """C++ spelling of a parameter type, adding the declarations it needs; None if unsupported."""
    t = t.replace(STRING, 'std::string')
    if t in BUILTIN or t in ('std::string const&', 'std::string'):
        return t
    m = re.fullmatch(r'([A-Za-z_][\w:]*)( const)?(\*+|&)', t)
    if m:
        name = m.group(1)
        if name in BUILTIN or name == 'void':
            return t
        for ns in NAMESPACES:
            if name.startswith(ns) and '::' not in name[len(ns):]:
                inner = name[len(ns):]
                spaces = ns.rstrip(':').split('::')
                decls.add(''.join(f'namespace {s} {{ ' for s in spaces) + f'class {inner};' + ' }' * len(spaces))
                return t
        if '::' not in name and name != cls:
            decls.add(f'class {name};')
            return t
        if name == cls:
            return t
        return None
    if re.fullmatch(r'[A-Za-z_]\w*', t) and t != cls:     # enum passed by value
        decls.add(f'enum {t} {{}};')
        return t
    if t.startswith(cls + '::') and re.fullmatch(r'[A-Za-z_]\w*', t[len(cls) + 2:]):
        return ('nested', t[len(cls) + 2:])
    return None


def immediate(op):
    m = re.search(r'#(-?0x[0-9a-f]+|-?\d+)', op)
    return int(m.group(1), 0) if m else 0


def analyse(orig, name, demangled):
    a, t, _ = orig.sym[name]
    s = shape(orig, a, t)
    rule = RULES.get(s)
    if not rule:
        return None
    parsed = parse(demangled)
    if not parsed or parsed[1] in (parsed[0], '~' + parsed[0]):   # constructors and destructors: not yet
        return None
    ins = list(md.disasm(orig.bytes_at(a, t), a))
    kind, mtype = rule
    offset, value = None, None
    if kind in ('get', 'set'):
        mem = [i for i in ins if '[x0' in i.op_str][0]
        offset = immediate(mem.op_str.split('[x0')[1])
    elif kind == 'strget':
        word = int.from_bytes(orig.bytes_at(ins[2].address, 4), 'little')
        target = orig.name_code(branch_target(word, ins[2].address)) if is_branch(word) else None
        if not target or not target[1].startswith(STRING_COPY_PREFIX) or not target[1].endswith(('C1ERKS5_', 'C2ERKS5_')):
            return None
        offset = immediate(ins[0].op_str)
    elif kind == 'strset':
        offset = immediate(ins[0].op_str)
    elif kind == 'const':
        value = 0 if 'wzr' in ins[0].op_str else immediate(ins[0].op_str)
    return {'sym': name, 'kind': kind, 'type': mtype, 'offset': offset, 'value': value,
            'cls': parsed[0], 'method': parsed[1], 'params': parsed[2], 'const': parsed[3]}


def write_class(cls, funcs, out_dir):
    decls, nested, members, body = set(), set(), {}, []
    kept = []
    for f in funcs:
        params, ok = [], True
        for p in f['params']:
            ct = c_type(p, cls, decls)
            if ct is None:
                ok = False
                break
            if isinstance(ct, tuple):
                nested.add(ct[1])
                ct = ct[1]
            params.append(ct)
        if not ok:
            continue
        mtype = f['type']
        if f['kind'] == 'set':
            if len(params) != 1:
                continue
            p = params[0]
            if mtype == 'int' and (p in ('float', 'double', 'bool') or p.endswith(('*', '&'))):
                continue
            if mtype == 'ptr' and not (p.endswith('*') or p in ('long', 'unsigned long', 'long long', 'unsigned long long')):
                continue
            if mtype in ('float', 'double') and p != mtype:
                continue
            if mtype == 'bool' and p != 'bool':
                continue
            if mtype == 'char' and p not in ('char', 'signed char', 'unsigned char'):
                continue
            mtype = p if p not in ('std::string const&',) else mtype
        if f['kind'] == 'strset' and params not in (['std::string const&'], ['std::string']):
            continue
        if f['kind'] in ('get', 'strget', 'const') and params:
            continue
        f['params_c'], f['mtype'] = params, mtype
        if f['offset'] is not None:
            key = f['offset']
            previous = members.get(key)
            if previous and previous != mtype:
                members[key] = 'conflict'
            elif not previous:
                members[key] = mtype
        kept.append(f)
    # layout: members sorted by offset, dropped if they overlap
    layout, end, good = [], 0, {}
    for off in sorted(members):
        mtype = members[off]
        if mtype == 'conflict':
            continue
        size = 8 if mtype.endswith('*') or mtype in ('ptr', 'long', 'unsigned long', 'long long', 'unsigned long long', 'double') \
            else 24 if mtype == 'string' else 1 if mtype in ('bool', 'char', 'signed char', 'unsigned char') \
            else 2 if 'short' in mtype else 4
        if off < end or off % min(size, 8):
            continue
        if off > end:
            layout.append(f'    char _pad{end:x}[{off - end:#x}];')
        spelled = {'ptr': 'void*', 'string': 'std::string'}.get(mtype, mtype)
        layout.append(f'    {spelled} m_{off:x};')
        good[off] = spelled
        end = off + size
    results = []
    for f in kept:
        if f['offset'] is not None and f['offset'] not in good:
            continue
        sig = f'{f["method"]}(' + ', '.join(f'{p} a{i}' for i, p in enumerate(f['params_c'])) + ')' + (' const' if f['const'] else '')
        m = f'm_{f["offset"]:x}' if f['offset'] is not None else ''
        k = f['kind']
        ret = {'get': good.get(f['offset']), 'strget': 'std::string', 'const': 'int'}.get(k, 'void')
        stmt = {'get': f'return {m};', 'strget': f'return {m};', 'set': f'{m} = a0;', 'strset': f'{m} = a0;',
                'empty': '', 'const': f'return {f["value"]};'}[k]
        body.append((ret, sig, stmt))
        results.append(f)
    if not results:
        return []
    # macOS disks ignore case: two classes differing only by case get distinct file names
    stem, k = cls, 2
    while stem.lower() in USED_STEMS:
        stem, k = f'{cls}_{k}', k + 1
    USED_STEMS.add(stem.lower())
    with open(os.path.join(out_dir, f'{stem}.cpp'), 'w') as fh:
        fh.write('// Generated by tools/autogen.py\n#include <string>\n')
        fh.writelines(d + '\n' for d in sorted(decls))
        fh.write(f'class {cls} {{\npublic:\n')
        fh.writelines(f'    enum {n} {{}};\n' for n in sorted(nested))
        fh.writelines(line + '\n' for line in layout)
        fh.writelines(f'    {ret} {sig};\n' for ret, sig, _ in body)
        fh.write('};\n')
        for ret, sig, stmt in body:
            fh.write(f'{ret} {cls}::{sig} {{ {stmt} }}\n')
    return results


def main():
    p = argparse.ArgumentParser()
    p.add_argument('lib')
    p.add_argument('out')
    p.add_argument('--classes', type=int, default=0, help='random sample of classes (0: all)')
    p.add_argument('--seed', type=int, default=1)
    a = p.parse_args()
    orig = Original(a.lib)
    by_class, kinds_seen = collections.defaultdict(list), collections.Counter()
    for name, demangled in game_functions(orig):
        if orig.sym[name][1] > 64:
            continue
        f = analyse(orig, name, demangled)
        if f:
            by_class[f['cls']].append(f)
            kinds_seen[f['kind']] += 1
    classes = sorted(by_class)
    if a.classes:
        random.Random(a.seed).shuffle(classes)
        classes = classes[:a.classes]
    os.makedirs(a.out, exist_ok=True)
    kinds = {}
    for cls in classes:
        for f in write_class(cls, by_class[cls], a.out):
            kinds[f['sym']] = f['kind']
    with open(os.path.join(a.out, 'kinds.json'), 'w') as fh:
        json.dump(kinds, fh)
    candidates = sum(len(by_class[c]) for c in classes)
    print(f'rule candidates in the whole game: {sum(kinds_seen.values())} {dict(kinds_seen)}')
    print(f'sample: {len(classes)} classes, {candidates} candidates, {len(kinds)} written')


if __name__ == '__main__':
    main()
