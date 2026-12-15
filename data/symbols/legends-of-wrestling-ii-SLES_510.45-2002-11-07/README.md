# Legends of Wrestling II: Nov 7, 2002 prototype

Original names kept in this prototype's program: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Legends of Wrestling II |
| Region | Europe (PAL) (from the serial) |
| Serial | SLES_510.45 |
| Build date | Nov 7, 2002 16:18:56 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Legends of Wrestling II (Nov 7, 2002 prototype)](https://hiddenpalace.org/Legends_of_Wrestling_II_(Nov_7,_2002_prototype)); disc image from the Internet Archive item [LegendsofWrestlingIINov72002prototype](https://archive.org/details/LegendsofWrestlingIINov72002prototype), file `Legends of Wrestling II (Nov 7, 2002 prototype).7z` |

## Program

`SLES_510.45` on the disc.

| | |
|---|---|
| SHA-1 | `dfca1c272831d8f8e2d90148aaf6d6510ca9c6e0` (10,794,492 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2) |
| Named functions | 5,180 |
| Named variables | 4,586 |
| Debug information | DWARF 1: 1,057 types, 4,285 prototypes, 2,089 variables |
| Source files named | 253 |

Files: [`symbols.tsv`](symbols.tsv), [`sources.txt`](sources.txt), [`types.txt`](types.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
