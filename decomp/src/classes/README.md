# Whole classes

70 classes of the game, one `.cpp` file each, with one shared set of headers (`include/`). Unlike the
batches next to this folder, these files compile as they are, whole, and link together.

| Family | Files |
|---|---|
| Battle: `BattleManager`, `BattleUnit`, parties, units, skills, damage, effects | 28 |
| Units and squads: every `Unit…` and `PartyEdit…` screen (summon and dictionary screens excluded) | 35 |
| Sample of other screens: options, daily login, raid item, friend slots, challenge conditions, campaign bonus, and `UnitListBaseScene`, the base of the unit lists | 7 |

## State

`scripts/classes.sh` compiles the files with the original compiler and compares them with
`libgame.so`:

- 70 of 70 files compile, 4,188 of 4,199 functions are identical (1,712,896 of 1,806,172 bytes);
- the 11 others are written too: most differ by a few instructions or by their order. The largest,
  `BattleUnit::procCommand`, differs by 7 instructions out of 18,657;
- the 126 vtables are the game's, entry by entry;
- the objects link with `libgame.so`: nothing undefined, no duplicate.

`functions.txt` lists the functions with their size in the game; `different.txt` lists the ones that
are not identical, with the reason. The control fails if any other function differs.

A real game ran with this code in place of its own (December 2026, Android emulator): six kinds of
battle, 33 of the 35 unit and squad screens and most of the sampled ones, without a crash caused by
it. Functions that the trials never called are proved by the comparison only.

## Reading the files

- Names of classes and functions, and offsets of members, come from the library: they are exact.
- A member whose name is unknown is called by its offset (`m_48`). Return types and member types were
  deduced from the code that uses them; where nothing used them, they are guesses.
- A `char _p1a[0x3]` member is padding or a member not known yet.
- Functions are in the order of the library.
- The names of local variables are ours.
- `src/autogen/` still holds rule-written copies of some small functions of these classes. The two
  folders are never built together; here is the reference.

## Changing a class

Keep `scripts/verify.sh src/classes/X.cpp` identical while renaming or retyping. Identical functions
do not prove a class: the vtables and the link, checked by `scripts/classes.sh`, catch a virtual
method missing from a header or a helper that exists nowhere.

`scripts/verify.sh` alone reports a few functions as different although they are identical: it does
not know the constant arrays that the compiler stores as wide strings (`tools/constants.py`, used by
`scripts/classes.sh`).

This code reproduces the game's own code: see `NOTICE` at the root of the repository for its terms.
