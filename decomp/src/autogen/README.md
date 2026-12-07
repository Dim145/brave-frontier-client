# Functions written by rule

These files were written by `tools/autogen.py`, without hand or agent work. Each one holds the
trivial functions of one game class:
- getters and setters;
- empty bodies;
- functions that return a constant;
- `std::string` getters and setters.

The class layout in each file only places the members at the offsets the original reads. Names
like `m_48` are those offsets; the padding arrays stand for members not known yet.

**State (December 2026)**: 12,823 functions in 1,554 classes. Each one was compiled with the
original compiler and found identical to `libgame.so` by `tools/compare.py`. `kinds.json` maps each
mangled name to its rule (`get`, `set`, `empty`, `const`, `strget`, `strset`).

Regenerate and check (the files are rewritten from scratch, so do not edit them by hand):

```bash
BF_LIBGAME=<libgame.so> BF_DECOMPFRONTIER=<decompfrontier clone> BF_OUTPUT=<new empty directory> \
  scripts/decomp.sh bash tools/autogen-internal.sh
```

To decompile a class by hand, start from its file here. Move the class to `src/`, give its members
their real names and types, and remove it from this directory.
