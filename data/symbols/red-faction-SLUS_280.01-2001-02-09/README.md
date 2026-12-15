# Red Faction: Feb 9, 2001 prototype

Original names kept in this prototype's programs: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Red Faction |
| Region | North America (NTSC-U) (from the serial) |
| Serial | SLUS_280.01 |
| Build date | Feb 9, 2001 16:03:32 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Red Faction (Feb 9, 2001 prototype)](https://hiddenpalace.org/Red_Faction_(Feb_9,_2001_prototype)); disc image from the Internet Archive item [RedFactionFeb92001prototype](https://archive.org/details/RedFactionFeb92001prototype), file `Red Faction (Feb 9, 2001 prototype).7z` |

## Programs

### `SLUS_280.01`

| | |
|---|---|
| SHA-1 | `f4a84686ed4dbbeb0bf18d2829f8c1df2123ffd2` (10,346,844 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2) |
| Named functions | 5,699 |
| Named variables | 3,075 |
| Debug information | DWARF 1: 624 types, 4,490 prototypes, 1,094 variables |
| Source files named | 264 |

Files: [`symbols.tsv`](symbols.tsv), [`sources.txt`](sources.txt), [`types.txt`](types.txt)

### `PS2SND.IRX`

| | |
|---|---|
| SHA-1 | `b60c71716b9ff7d1054cb1701b3d10d11aa134f4` (94,768 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2_IOP) |
| Named functions | 68 |
| Named variables | 51 |
| Debug information | DWARF 1: 16 types, 68 prototypes, 29 variables |
| Source files named | 5 |

Files: [`PS2SND.IRX/symbols.tsv`](PS2SND.IRX/symbols.tsv), [`PS2SND.IRX/sources.txt`](PS2SND.IRX/sources.txt), [`PS2SND.IRX/types.txt`](PS2SND.IRX/types.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
