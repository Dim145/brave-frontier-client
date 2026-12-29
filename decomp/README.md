# Matching decompilation of `libgame.so`

Tooling of batch C5: rewrite game functions in C++ so that, compiled with the original compiler,
they produce **the same instructions** as `libgame.so` (Brave Frontier Global 2.19.6.0, arm64, Build
ID `d0c5b70a…`). The comparison with the binary serves as an oracle: an "identical" function does
exactly what the original does.

Nothing is installed on the machine: everything goes through Docker. `libgame.so` comes from each
person's own APK and is never copied into this repository.

## The original compiler

`libgame.so` carries in `.comment`: `Android (7019983 based on r365631c3) clang version 9.0.9`, the
one of NDK r21e. Options found by calibration (`src/CampaignFlgMst.cpp`: 29 identical functions):

- ndk-build options for arm64 in release: `-O2`, `-fpic`, `-ffunction-sections`, `-fdata-sections`,
  `-funwind-tables`, `-fstack-protector-strong`, no exceptions, with RTTI;
- **`-D_FORTIFY_SOURCE=2`** (enabled by default by the NDK since r21): without it, the copy
  constructor of `std::string` is inlined, whereas the game calls it;
- libc++ headers from `sources/cxx-stl`;
- `-std=gnu++14` (or later): in gnu++11, libc++ does not zero the `std::map` iterator, which the
  `CCMutableDictionary` constructor initialises;
- cocos2d-x 2.0.3 without its assertions (empty `CCAssert`).

`-Os`, `-Oz` and `-O3` clearly diverge. The split into files matters too: the game puts each class
in its own `.cpp`. A trivial accessor of another class called through `bl` (and not inlined) shows
that it was defined in another file.

## Images

| Image | Contents | Platform |
|---|---|---|
| `bf-client:decomp` (`docker/Dockerfile`) | NDK r21e (LLVM toolchain, sysroot, libc++), Python, pyelftools, capstone | linux/amd64 (NDK r21e only exists for x86_64) |
| `bf-client:ghidra` (`docker/ghidra/Dockerfile`) | Ghidra 12.2, Java 25 | linux/amd64 (Ghidra's native decompiler only exists for x86_64) |

## Commands

Common variables: `BF_LIBGAME` (the original `libgame.so`, arm64) and `BF_DECOMPFRONTIER` (clone of
[decompfrontier/client](https://github.com/decompfrontier/client) at the pinned commit, for the
cocos2d-x 2.0.3 headers and `CCMutableArray.h`).

```bash
scripts/disas.sh <symbol>...                 # annotated disassembly of the original
scripts/inventory.sh '<regex>'               # functions whose symbol matches
scripts/vtable.sh <mangled class>            # entries of a vtable, with their offsets
scripts/verify.sh src/X.cpp [-- --sym S --diff]   # compile and compare
BF_OUTPUT=<directory> scripts/ghidra.sh quick <list>     # C pseudo-code, without analysis (6 min)
BF_OUTPUT=<directory> scripts/library.sh   # libbfdecomp.so, functions put into the game
scripts/classes.sh                           # compile and compare every whole class (src/classes/)
scripts/decomp.sh aarch64-linux-android-c++filt <symbol>   # demangle a name
```

`verify.sh` compiles each file, then `tools/compare.py` compares each function of the object
with the one of the same name in `libgame.so`:

- the bytes outside address fields must be equal;
- each address field (relocation of the object) must designate the same thing: same function
  called (directly or through the PLT), same GOT entry, same symbol at the same offset, same string
  literal;
- an unnamed target (`static` function, local variable) must stay the same from one use to the next.

`verify.sh` accepts several files, including several variants of the same function (one verdict
per object). For a differing function, it gives the similarity of the mnemonic sequences: a moved
block counts many differences but keeps a high similarity. A call that the original makes to an
unnamed instantiation (an `operator+` of `std::string` kept local) is compared like a local target.

`ghidra.sh quick` imports `libgame.so` without analysis, at base address 0 (same addresses as our
tools), creates the called functions with their names and the strings read
(`tools/ghidra_hints.py`), then decompiles the listed functions. The full analysis (`analyze`) had
not finished after 55 min under Rosetta.

The sources are copied into the container by a tar stream (Docker Desktop sometimes serves a stale
mount). The index of `libgame.so` (symbols, PLT, relocations) is kept in the
`bf-client-decomp-cache` volume.

## In the game: `libbfdecomp.so`

A function identical to the binary can replace the original in the real game:

```bash
BF_OUTPUT=<directory> scripts/library.sh   # libbfdecomp.so, from replacements/list.txt
```

- `replacements/list.txt`: one source file and one symbol per line. The selected files must be
  identical to the binary, with no scaffolding and no differing weak function: the library calls
  its own copies of the functions it defines.
- `tools/replacements.py` writes an assembly wrapper per function: it preserves the argument
  registers, records the first call in the Android log, then jumps to the decompiled version.
  `bfdecomp_table` is the only exported symbol (version script); everything else is local.
- The library depends on `libgame.so` (`DT_NEEDED`), which provides everything it calls.
- 16 KB pages: `-z max-page-size=16384` is not enough with the NDK r21e linker;
  `-z common-page-size=16384` also aligns the end of `GNU_RELRO`. Without it, the global variables
  with constructors (cocos2d-x has some) fall into the protected page, and loading crashes.

Test of 2026-11-16 on the Android 16 emulator with 16 KB pages, account transferred onto a copy of
the database: the 7 functions of the list are put in place, 6 are used in the game (reading of the
`TrophyGradeMst` and `StampSetMst` tables, button labels of `ConfirmScene`,
`BitmapLabel::setPosition` on every screen, home screen badge, unit list), with no visible
difference and no crash.

## Method (lessons from the C5 pilot)

- One class per `.cpp` file, like the game. A trivial accessor of another class called through `bl`
  shows that it was in another file.
- The neighbours in the same `.cpp` matter: a function that is inlined (in-place copy of
  `std::string`, merged stack slots) or that does not use `this` (the compiler then leaves `x0`
  undefined at the call) must be written too.
- The exact shape of the C++ matters: named variable or temporary, nested `if`s or `&&`, operand
  order, `!= ""` rather than `.empty()`, declaration order (it sets the order of the stack slots).
- Layouts: `cocos2d::CCObject` is 0x18 bytes; `CCPoint` inherits from `CCObject` (0x20); the
  members of a class derived from `CCNode` start in the base's tail padding; `tbnz w, #0` on a byte
  shows a bit field.
- Ghidra's pseudo-code helps with the structure of a large, heavily branching function; under 1 KB,
  the annotated disassembly is faster to read.

Results of the pilot (November 2026), each function re-checked by `verify.sh`:

- 123 functions of `libgame.so` (49,736 bytes), drawn at random by size bands or in families of MST
  tables, in `src/<batch>/`;
- 119 identical (36,456 bytes); the other 4 have a similarity of 90.6 to 99.9 %;
- up to 4 KB, all the functions given to Claude Opus are identical (98 out of 98); beyond that, one
  in three;
- some functions only pass with neighbours from the same file written as "scaffolding" (plausible
  or stubbed): they are not the original, and a "Scaffolding" comment marks them.

## Layout

| Path | Contents |
|---|---|
| `src/` | decompiled functions and headers of the game's classes (`src/classes/`: whole classes; `src/<batch>/`: batches of the C5 and DP1 pilots; `src/autogen/`: functions written by rule) |
| `tools/classes.py`, `tools/constants.py` | control of the whole classes: functions, constants, vtables, link |
| `tools/bfelf.py` | reading of `libgame.so`: symbols, PLT, GOT, strings |
| `tools/compare.py` | function-by-function comparison |
| `tools/disas.py`, `tools/inventory.py`, `tools/vtable.py` | annotated disassembly, inventory, vtables |
| `replacements/list.txt`, `tools/replacements.py`, `tools/library-internal.sh` | functions put into the game (`libbfdecomp.so`) |
| `tools/options.sh` | calibrated compile options |
| `tools/ghidra/`, `tools/ghidra_hints.py` | Ghidra scripts (analysis settings, pseudo-code export), names given to Ghidra |
| `scripts/` | Docker launchers |
| `tools/shapes.py` | groups the game's functions by normalised instruction sequence ("shape") |
| `tools/autogen.py`, `tools/autogen-internal.sh` | trivial functions written by rule, without an agent (DP1) |
| `tools/cards.py` | compact work cards for agents: disassembly with readable names, callees, nearest neighbours (DP1) |

## Whole classes (December 2026)

`src/classes/` holds 70 classes as real source files: the battle engine, the unit and squad screens,
and a few other screens. They share one set of headers, compile whole and link together. State, trials
in the game and conventions: [src/classes/README.md](src/classes/README.md).

## Lean pipeline (DP1 pilot, December 2026)

The pilot measured what tooling can take off the agents' token bill:

- **Rules instead of agents for small functions.** Among the game's 27,396 functions of 64 bytes or
  less, 45 shapes cover 82 %.
  - `scripts/decomp.sh bash tools/autogen-internal.sh [--classes N --seed S]` writes six kinds of
    them: getters, setters, empty bodies, constants, and `std::string` getters and setters. Each
    class gets a layout built from the offsets it reads.
  - It then compiles them and compares them with the original. Over the whole game, all 12,823
    written functions were identical, out of 13,633 candidates. They are kept in `src/autogen/`,
    one file per class (1,554 classes).
- **Work cards instead of exploration.** `tools/cards.py` prepares one file per function, and the
  agent reads only that file.
  - `--draw <seed> <min>:<max>:<count>…` picks functions whose shape no other function shares.
  - `compare.py --diff --compact` prints only the differing lines, with 2 lines of context.
- **A cheap model first, then escalation.** Results on 10 unique functions (7,084 bytes):
  - Claude Sonnet matched 8 of them (87 % of the bytes) for about 242,000 agent tokens;
  - Claude Opus, starting from Sonnet's attempts, matched the last two for about 267,000 more.
  - The hard remainder costs as much as everything else.

Shapes by size band: functions of 65 B to 1 KB repeat a shape for 38 % of their bytes, those of 1 to
4 KB for 14 %, those above 4 KB for 3 %. Most of the code is unique, and that unique code is where
the cost lies.
