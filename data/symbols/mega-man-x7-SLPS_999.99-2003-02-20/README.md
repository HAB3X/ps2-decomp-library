# Mega Man X7: Feb 20, 2003 prototype

Original names kept in this prototype's program: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Mega Man X7 |
| Region | Japan (NTSC-J) (from the serial) |
| Serial | SLPS_999.99 |
| Build date | Feb 20, 2003 03:26:06 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Mega Man X7 (Feb 20, 2003 prototype)](https://hiddenpalace.org/Mega_Man_X7_(Feb_20,_2003_prototype)) |

## Program

`SLPS_999.99` on the disc.

| | |
|---|---|
| SHA-1 | `f67b96d24c83e659fe4ff2d0f07a25041e650084` (10,635,228 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2) |
| Named functions | 9,208 |
| Named variables | 4,583 |
| Debug information | DWARF 1: 430 types, 4,502 prototypes, 1,252 variables |
| Source files named | 189 |

Files: [`symbols.tsv`](symbols.tsv), [`sources.txt`](sources.txt), [`types.txt`](types.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
