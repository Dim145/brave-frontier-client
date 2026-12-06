"""Builds the client APK, in the bf-client:build image (started by scripts/build.sh).

1. Takes from the supplied APK what the repository does not contain, because it is game data, and
   realigns the two libraries for 16 KB pages (tools/align_16k.py):
   - lib/arm64-v8a/libgame.so and libc++_shared.so (the game's native code, original or patched
     by bfpatch.py); libcrashlytics.so is left out, libgame.so does not depend on it;
   - the whole of assets/ (embedded game files, including those bfpatch.py adds);
   - the icons (res/mipmap-*/ic_launcher*.png), the notification icon
     (res/drawable-*/ic_stat_notify_icon.png) and the opening video (res/raw/opening.mp4).
2. Runs Gradle (assembleRelease) with this folder, the package and the display name.
3. Signs the APK with the key described by a keystore.properties file (storeFile, alias,
   password), then verifies it. Passwords go through the environment, never displayed.

  python3 -I tools/build.py --apk /input/x.apk --output /output/y.apk \
      [--package sg.gumi.bravefrontdev] [--name "BF Dev (local)"] [--props /keys/keystore.properties]
"""
import argparse
import hashlib
import os
import re
import shutil
import subprocess
import sys
import tempfile
import zipfile
from pathlib import Path, PurePosixPath

CLIENT = Path(__file__).resolve().parent.parent
LIBS = ('libgame.so', 'libc++_shared.so')
RES = [
    (re.compile(r'res/mipmap-([a-z]+dpi)(?:-v4)?/(ic_launcher(?:_foreground)?\.png)'), 'mipmap-{0}/{1}'),
    (re.compile(r'res/drawable-([a-z]+dpi)(?:-v4)?/(ic_stat_notify_icon\.png)'), 'drawable-{0}/{1}'),
    (re.compile(r'res/raw/(opening\.mp4)'), 'raw/{0}'),
]


def is_safe(name: str) -> bool:
    """Rejects paths that would leave the extraction folder."""
    p = PurePosixPath(name)
    return not p.is_absolute() and '..' not in p.parts


def add_assets(folders: list[Path], dest: Path) -> None:
    """Game files to add or replace in assets/ (transfer screens, French text_local.csv
    …), then removal of what the repository provides itself (app/src/main/assets)."""
    for folder in folders:
        n = 0
        for f in sorted(folder.rglob('*')):
            if f.is_file():
                target = dest / 'assets' / f.relative_to(folder)
                target.parent.mkdir(parents=True, exist_ok=True)
                shutil.copyfile(f, target)
                n += 1
        print(f'  assets added from {folder}: {n} files')
    repo_assets = CLIENT / 'app' / 'src' / 'main' / 'assets'
    for f in repo_assets.rglob('*'):
        if f.is_file():
            (dest / 'assets' / f.relative_to(repo_assets)).unlink(missing_ok=True)


def extract(apk: Path, dest: Path) -> None:
    if dest.exists():
        shutil.rmtree(dest)
    (dest / 'jniLibs' / 'arm64-v8a').mkdir(parents=True)
    seen = {'libs': 0, 'assets': 0, 'res': 0}
    with zipfile.ZipFile(apk) as z:
        for info in z.infolist():
            name = info.filename
            if info.is_dir() or not is_safe(name):
                continue
            if name.startswith('lib/arm64-v8a/') and PurePosixPath(name).name in LIBS:
                target, key = dest / 'jniLibs' / 'arm64-v8a' / PurePosixPath(name).name, 'libs'
            elif name.startswith('assets/'):
                target, key = dest / name, 'assets'
            else:
                target = None
                for pattern, template in RES:
                    m = pattern.fullmatch(name)
                    if m:
                        target, key = dest / 'res' / template.format(*m.groups()), 'res'
                        break
                if target is None:
                    continue
            target.parent.mkdir(parents=True, exist_ok=True)
            with z.open(info) as src, open(target, 'wb') as dst:
                shutil.copyfileobj(src, dst)
            seen[key] += 1
    if seen['libs'] != len(LIBS):
        raise SystemExit(f'{apk}: lib/arm64-v8a/{{{",".join(LIBS)}}} expected, aborting')
    lib = dest / 'jniLibs' / 'arm64-v8a' / 'libgame.so'
    head = lib.read_bytes()[:20]
    if head[:4] != b'\x7fELF' or head[18:20] != b'\xb7\x00':
        raise SystemExit('libgame.so: AArch64 ELF expected, aborting')
    fingerprint = hashlib.sha256(lib.read_bytes()).hexdigest()
    print(f'  extracted: {seen["libs"]} libraries, {seen["assets"]} assets/ files, {seen["res"]} resources')
    print(f'  libgame.so SHA-256 {fingerprint}')
    # 16 KB pages (Android 15 and later): see tools/align_16k.py.
    for name in LIBS:
        path = dest / 'jniLibs' / 'arm64-v8a' / name
        subprocess.run([sys.executable, '-I', str(CLIENT / 'tools' / 'align_16k.py'), str(path), str(path)],
                       check=True)


def read_props(path: Path) -> dict[str, str]:
    props = {}
    for line in path.read_text().splitlines():
        if '=' in line and not line.lstrip().startswith('#'):
            k, v = line.split('=', 1)
            props[k.strip()] = v.strip()
    for key in ('storeFile', 'alias', 'password'):
        if key not in props:
            raise SystemExit(f'{path}: key {key} missing, aborting')
    store = Path(props['storeFile'])
    if not store.is_absolute() or not store.exists():
        store = path.parent / store.name  # key stored next to the properties file
    if not store.exists():
        raise SystemExit(f'{path}: keystore not found, aborting')
    props['storeFile'] = str(store)
    return props


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument('--apk', type=Path, required=True)
    ap.add_argument('--output', type=Path, required=True)
    ap.add_argument('--package', default='sg.gumi.bravefrontdev')
    ap.add_argument('--name', default='BF Dev (local)')
    ap.add_argument('--props', type=Path)
    ap.add_argument('--assets', type=Path, action='append', default=[],
                    help="folder of files to add to assets/ (repeatable)")
    ap.add_argument('--native', type=Path, action='append', default=[],
                    help="library to add to lib/arm64-v8a, for example libbfdecomp.so (repeatable)")
    args = ap.parse_args()
    if not re.fullmatch(r'[a-z][a-z0-9_]*(\.[a-z][a-z0-9_]*)+', args.package):
        raise SystemExit('--package: Java package name expected')

    # A private folder (mode 0700): no other user of the host can swap a library in it.
    extracted = Path(tempfile.mkdtemp(prefix='bf-extracted-')) / 'extracted'
    print(f'Extracting {args.apk.name}')
    extract(args.apk, extracted)
    add_assets(args.assets, extracted)
    for lib in args.native:
        if not re.fullmatch(r'lib[a-z0-9_]+\.so', lib.name) or lib.name in LIBS:
            raise SystemExit(f'--native: {lib.name}: library name rejected')
        shutil.copyfile(lib, extracted / 'jniLibs' / 'arm64-v8a' / lib.name)
        print(f'  added: lib/arm64-v8a/{lib.name}')

    print('Gradle: assembleRelease')
    subprocess.run(['gradle', '--no-daemon', '--console=plain', '-q', 'assembleRelease',
                    f'-Pbf.extracted={extracted}', f'-Pbf.package={args.package}', f'-Pbf.name={args.name}'],
                   cwd=CLIENT, check=True)
    raw = CLIENT / 'app' / 'build' / 'outputs' / 'apk' / 'release' / 'app-release-unsigned.apk'

    args.output.parent.mkdir(parents=True, exist_ok=True)
    if args.props is None:
        shutil.copyfile(raw, args.output)
        print(f'Wrote {args.output} (unsigned)')
        return 0
    props = read_props(args.props)
    env = {**os.environ, 'BF_KS_PASS': props['password']}
    subprocess.run(['apksigner', 'sign', '--ks', props['storeFile'], '--ks-key-alias', props['alias'],
                    '--ks-pass', 'env:BF_KS_PASS', '--key-pass', 'env:BF_KS_PASS',
                    '--out', str(args.output), str(raw)], check=True, env=env)
    subprocess.run(['apksigner', 'verify', str(args.output)], check=True)
    Path(str(args.output) + '.idsig').unlink(missing_ok=True)
    fingerprint = hashlib.sha256(args.output.read_bytes()).hexdigest()
    print(f'Wrote {args.output} ({args.output.stat().st_size / 1e6:.1f} MB), signed and verified, SHA-256 {fingerprint}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
