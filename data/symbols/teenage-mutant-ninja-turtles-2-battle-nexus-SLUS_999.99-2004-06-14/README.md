# Teenage Mutant Ninja Turtles 2: Battle Nexus: Jun 14, 2004 prototype

Original names kept in this prototype's program: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Teenage Mutant Ninja Turtles 2: Battle Nexus |
| Region | North America (NTSC-U) (from the serial) |
| Serial | SLUS_999.99 |
| Build date | Jun 14, 2004 22:46:51 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Teenage Mutant Ninja Turtles 2: Battle Nexus (Jun 14, 2004 prototype)](https://hiddenpalace.org/Teenage_Mutant_Ninja_Turtles_2:_Battle_Nexus_(Jun_14,_2004_prototype)); disc image from the Internet Archive item [TeenageMutantNinjaTurtles2BattleNexusJun142004prototype](https://archive.org/details/TeenageMutantNinjaTurtles2BattleNexusJun142004prototype), file `Teenage Mutant Ninja Turtles 2 - Battle Nexus (Jun 14, 2004 prototype).7z` |

## Program

`SLUS_999.99` on the disc.

| | |
|---|---|
| SHA-1 | `40befd7749e6112063f61047861e72370959fca5` (24,159,468 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2) |
| Named functions | 14,571 |
| Named variables | 14,190 |
| Debug information | DWARF 1: 2,251 types, 7,297 prototypes, 2,366 variables |
| Source files named | 580 |

Files: [`symbols.tsv`](symbols.tsv), [`sources.txt`](sources.txt), [`types.txt`](types.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
