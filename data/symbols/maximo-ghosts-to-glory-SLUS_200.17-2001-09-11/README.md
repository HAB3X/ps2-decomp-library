# Maximo: Ghosts to Glory: Sep 11, 2001 prototype

Original names kept in this prototype's programs: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Maximo: Ghosts to Glory |
| Region | North America (NTSC-U) (from the serial) |
| Serial | SLUS_200.17 |
| Build date | Sep 11, 2001 10:18:18 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Maximo: Ghosts to Glory (Sep 11, 2001 prototype)](https://hiddenpalace.org/Maximo:_Ghosts_to_Glory_(Sep_11,_2001_prototype)); disc image from the Internet Archive item [MaximoGhoststoGlorySep112001prototype](https://archive.org/details/MaximoGhoststoGlorySep112001prototype), file `Maximo - Ghosts to Glory (Sep 11, 2001 prototype).7z` |

## Programs

### `PSXIRX/MJOLNIR.IRX`

| | |
|---|---|
| SHA-1 | `eb2bd9323ae55ae581135257065a4346784f6932` (44,464 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2_IOP) |
| Named functions | 64 |
| Named variables | 150 |
| Debug information | none |
| Source files named | 0 |

Files: [`MJOLNIR.IRX/symbols.tsv`](MJOLNIR.IRX/symbols.tsv)

### `PSXIRX/MJOLNIRD.IRX`

| | |
|---|---|
| SHA-1 | `e275945c3ce62921a5e84b344db4e166519f4a18` (103,968 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2_IOP) |
| Named functions | 64 |
| Named variables | 150 |
| Debug information | DWARF 1: 18 types, 64 prototypes, 104 variables |
| Source files named | 3 |

Files: [`MJOLNIRD.IRX/symbols.tsv`](MJOLNIRD.IRX/symbols.tsv), [`MJOLNIRD.IRX/sources.txt`](MJOLNIRD.IRX/sources.txt), [`MJOLNIRD.IRX/types.txt`](MJOLNIRD.IRX/types.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
