# Jet Li: Rise to Honor: Sep 15, 2003 prototype

Original names kept in this prototype's program: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Jet Li: Rise to Honor |
| Region | unknown (from the serial) |
| Serial | TRIA_123.45 |
| Build date | Sep 15, 2003 18:01:53 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Jet Li: Rise to Honor (Sep 15, 2003 prototype)](https://hiddenpalace.org/Jet_Li:_Rise_to_Honor_(Sep_15,_2003_prototype)); disc image from the Internet Archive item [JetLiRisetoHonorSep152003prototype](https://archive.org/details/JetLiRisetoHonorSep152003prototype), file `Jet Li - Rise to Honor (Sep 15, 2003 prototype).7z` |

## Program

`TRIA_123.45` on the disc.

| | |
|---|---|
| SHA-1 | `9f0bd8ed97ee88a956d17864c86a1d24c971bd75` (6,836,388 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2) |
| Named functions | 0 |
| Named variables | 0 |
| Debug information | DWARF 1: 533 types, 809 prototypes, 342 variables |
| Source files named | 75 |

Files: [`symbols.tsv`](symbols.tsv), [`sources.txt`](sources.txt), [`types.txt`](types.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
