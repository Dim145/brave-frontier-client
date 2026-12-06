"""Generates the empty classes ("stubs") of the Tapjoy SDK that the game's native code calls.

libgame.so embeds Tapjoy's C++ glue: it looks up com/tapjoy/... classes through JNI and
calls their methods. The SDK is removed from the client; these classes therefore keep their name, their
methods and their signatures, while doing nothing:
  - classes and interfaces of the public API: public and protected methods, empty bodies
    (default value), except the factories that must return an object (CORPS below);
  - com/tapjoy/internal/*Native: reproduced in full (private constructor, create(J) factory,
    native methods), because the native code instantiates them.

Source: the smali of the original classes.dex (apktool d), never committed.
  python3 -I tools/tapjoy_stubs.py <smali directory> <output java directory>
"""
import re
import sys
from pathlib import Path

START = [
    'com/tapjoy/TJActionRequest', 'com/tapjoy/TJPlacement', 'com/tapjoy/TJPrivacyPolicy',
    'com/tapjoy/Tapjoy', 'com/tapjoy/TapjoyConnectCore', 'com/tapjoy/internal/TapjoyNative',
    'com/tapjoy/internal/TJAwardCurrencyListenerNative', 'com/tapjoy/internal/TJConnectListenerNative',
    'com/tapjoy/internal/TJEarnedCurrencyListenerNative',
    'com/tapjoy/internal/TJGetCurrencyBalanceListenerNative',
    'com/tapjoy/internal/TJPlacementListenerNative', 'com/tapjoy/internal/TJSpendCurrencyListenerNative',
    'com/tapjoy/internal/TJVideoListenerNative',
]

# Imposed bodies: the native code uses the returned object.
BODIES = {
    ('com/tapjoy/internal/TapjoyNative', 'createPlacement'):
        'return new com.tapjoy.TJPlacement(context, name, listener);',
    ('com/tapjoy/internal/TapjoyNative', 'getPrivacyPolicy'):
        'return com.tapjoy.TJPrivacyPolicy.getInstance();',
    ('com/tapjoy/Tapjoy', 'getPrivacyPolicy'): 'return com.tapjoy.TJPrivacyPolicy.getInstance();',
    ('com/tapjoy/TJPrivacyPolicy', 'getInstance'): 'return INSTANCE;',
    ('com/tapjoy/TapjoyConnectCore', 'getInstance'): 'return INSTANCE;',
    ('com/tapjoy/Tapjoy', 'getVersion'): 'return "stub";',
}
# Fields added for these bodies.
ADDITIONS = {
    'com/tapjoy/TJPrivacyPolicy': '    private static final TJPrivacyPolicy INSTANCE = new TJPrivacyPolicy();\n',
    'com/tapjoy/TapjoyConnectCore': '    private static final TapjoyConnectCore INSTANCE = new TapjoyConnectCore();\n',
}
# Readable parameter names for the imposed bodies.
PARAMS = {('com/tapjoy/internal/TapjoyNative', 'createPlacement'): ['context', 'name', 'listener']}

PRIMITIVES = {'V': 'void', 'Z': 'boolean', 'B': 'byte', 'S': 'short', 'C': 'char', 'I': 'int',
             'J': 'long', 'F': 'float', 'D': 'double'}
DEFAULTS = {'void': None, 'boolean': 'false', 'byte': '0', 'short': '0', 'char': '0', 'int': '0',
          'long': '0L', 'float': '0f', 'double': '0d'}


def types(desc: str) -> list[str]:
    out, i = [], 0
    while i < len(desc):
        dims = 0
        while desc[i] == '[':
            dims, i = dims + 1, i + 1
        if desc[i] == 'L':
            j = desc.index(';', i)
            t, i = desc[i + 1:j].replace('/', '.').replace('$', '.'), j + 1
        else:
            t, i = PRIMITIVES[desc[i]], i + 1
        out.append(t + '[]' * dims)
    return out


def is_native(c: str) -> bool:
    return c.startswith('com/tapjoy/internal/') and c.endswith('Native') and c != 'com/tapjoy/internal/TapjoyNative'


def read(smali: Path, c: str) -> dict:
    t = (smali / (c + '.smali')).read_text()
    header = re.search(r'^\.class (.*?)L([^;]+);$', t, re.M)
    mods = header.group(1).split()
    cls = {
        'name': c, 'mods': mods,
        'super': re.search(r'^\.super L([^;]+);', t, re.M).group(1),
        'impl': re.findall(r'^\.implements L([^;]+);', t, re.M),
        'fields': [], 'methods': [],
    }
    for acc, name, typ, val in re.findall(r'^\.field ((?:[a-z]+ )*)([A-Za-z0-9_$]+):(\S+)(?: = (.*))?$', t, re.M):
        cls['fields'].append((acc.split(), name, types(typ)[0], val or None))
    for acc, name, args, ret in re.findall(
            r'^\.method ((?:[a-z-]+ )*)([A-Za-z0-9_$<>]+)\(([^)]*)\)(\S+)$', t, re.M):
        cls['methods'].append((acc.split(), name, types(args), types(ret)[0]))
    return cls


def references(cls: dict, everything: bool) -> set[str]:
    refs = {cls['super'], *cls['impl']}
    for acc, _name, args, ret in cls['methods']:
        if everything or {'public', 'protected', 'native'} & set(acc):
            refs |= {t.rstrip('[]') for t in args + [ret]}
    return {r.replace('.', '/') for r in refs}


def literal(typ: str, val: str | None) -> str | None:
    if val is None:
        return None
    if typ == 'java.lang.String':
        # pasted into Java source: only a plain literal, nothing that could close it
        return val if re.fullmatch(r'"[^"\\\n]*"', val) else None
    if typ in ('int', 'short', 'byte', 'char'):
        return str(int(val.rstrip('tsS'), 0)) if re.fullmatch(r'-?0x[0-9a-f]+[tsS]?', val) else None
    if typ == 'long':
        return str(int(val.rstrip('L'), 0)) + 'L' if re.fullmatch(r'-?0x[0-9a-f]+L', val) else None
    if typ == 'boolean':
        return val if val in ('true', 'false') else None
    return None


def java(cls: dict, known: set[str]) -> str:
    c = cls['name']
    pkg, simple = c.rsplit('/', 1)
    interface = 'interface' in cls['mods']
    full = is_native(c)
    lines = [f'package {pkg.replace("/", ".")};', '',
              '/** Stub generated by tools/tapjoy_stubs.py: the Tapjoy SDK is removed from the client. */']
    mods = [m for m in cls['mods'] if m in ('public', 'final', 'abstract')]
    if interface:
        mods = [m for m in mods if m == 'public']
    head = ' '.join(mods + ['interface' if interface else 'class', simple])
    sup = cls['super'].replace('/', '.')
    impl = [i.replace('/', '.') for i in cls['impl'] if i in known or not i.startswith('com/tapjoy/')]
    if not interface and sup != 'java.lang.Object':
        head += f' extends {sup}'
    if impl:
        head += (' extends ' if interface else ' implements ') + ', '.join(impl)
    lines.append(head + ' {')
    lines.append(ADDITIONS.get(c, '').rstrip('\n')) if c in ADDITIONS else None
    for acc, name, typ, val in cls['fields']:
        if 'synthetic' in acc:
            continue
        if not full and 'public' not in acc and 'protected' not in acc:
            continue
        lit_value = literal(typ, val)
        kept = [m for m in acc if m in ('public', 'protected', 'private', 'static')]
        if interface:
            lines.append(f'    {typ} {name} = {lit_value if lit_value is not None else DEFAULTS.get(typ, "null")};')
        elif 'final' in acc and 'static' in acc and lit_value is not None:
            lines.append(f'    {" ".join(kept)} final {typ} {name} = {lit_value};')
        elif full and 'final' in acc and 'static' not in acc:
            lines.append(f'    {" ".join(kept)} final {typ} {name};')
        else:
            lines.append(f'    {" ".join(kept)} {typ} {name};')
    for acc, name, args, ret in cls['methods']:
        if name == '<clinit>' or {'synthetic', 'bridge'} & set(acc):
            continue
        if not full and not ({'public', 'protected', 'native'} & set(acc)):
            continue
        names = PARAMS.get((c, name), [f'p{i}' for i in range(len(args))])
        params = ', '.join(f'{t} {n}' for t, n in zip(args, names))
        kept = [m for m in acc if m in ('public', 'protected', 'private', 'static', 'native', 'abstract')]
        if name == '<init>':
            if full and args == ['long']:
                body = 'if (p0 == 0L) {\n            throw new IllegalArgumentException();\n        }\n        this.a = p0;'
            else:
                body = ''
            lines.append(f'    {" ".join(m for m in kept if m != "static")} {simple}({params}) {{')
            lines.append(f'        {body}' if body else '')
            lines.append('    }')
            continue
        if interface:
            lines.append(f'    {ret} {name}({params});')
            continue
        if 'native' in acc or 'abstract' in acc:
            lines.append(f'    {" ".join(kept)} {ret} {name}({params});')
            continue
        if full and name == 'create' and args == ['long']:
            body = f'return new {simple}(p0);'
        elif (c, name) in BODIES:
            body = BODIES[(c, name)]
        elif DEFAULTS.get(ret, 'null') is None:
            body = ''
        else:
            body = f'return {DEFAULTS.get(ret, "null")};'
        lines.append(f'    {" ".join(kept)} {ret} {name}({params}) {{')
        if body:
            lines.append(f'        {body}')
        lines.append('    }')
    lines.append('}')
    return '\n'.join(l for l in lines if l is not None) + '\n'


def main() -> int:
    smali, output = Path(sys.argv[1]), Path(sys.argv[2])
    seen, todo, classes = set(), list(START), {}
    while todo:
        c = todo.pop()
        if c in seen:
            continue
        # the name becomes a path (smali in, java out): a plain class name only, no '..'
        if not re.fullmatch(r'[A-Za-z_$][A-Za-z0-9_$]*(/[A-Za-z_$][A-Za-z0-9_$]*)*', c):
            raise SystemExit(f'class name rejected: {c!r}')
        seen.add(c)
        cls = read(smali, c)
        classes[c] = cls
        for r in references(cls, is_native(c)):
            if r.startswith('com/tapjoy/') and r not in seen:
                todo.append(r)
    for c, cls in sorted(classes.items()):
        f = output / (c + '.java')
        f.parent.mkdir(parents=True, exist_ok=True)
        f.write_text(java(cls, set(classes)))
    print(f'{len(classes)} Tapjoy classes generated in {output}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
