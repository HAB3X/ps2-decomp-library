# Everblue 2: Oct 31, 2002 prototype

Original names kept in this prototype's programs: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Everblue 2 |
| Region | North America (NTSC-U) (from the serial) |
| Serial | SLUS_205.98 |
| Build date | Oct 31, 2002 14:26:19 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Everblue 2 (Oct 31, 2002 prototype)](https://hiddenpalace.org/Everblue_2_(Oct_31,_2002_prototype)); disc image from the Internet Archive item [Everblue2Oct312002prototype](https://archive.org/details/Everblue2Oct312002prototype), file `Everblue 2 (Oct 31, 2002 prototype).7z` |

## Programs

### `SLUS_205.98`

| | |
|---|---|
| SHA-1 | `4bd13d6893dd5c00f059d271699ec5e337a6a2c4` (8,661,108 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2) |
| Named functions | 4,779 |
| Named variables | 7,739 |
| Debug information | DWARF 1: 594 types, 3,883 prototypes, 2,947 variables |
| Source files named | 217 |

Files: [`symbols.tsv`](symbols.tsv), [`sources.txt`](sources.txt), [`types.txt`](types.txt)

### `MODULES/ADPCM.IRX`

| | |
|---|---|
| SHA-1 | `5ea609f260ad1a24c91c23959262125a05adf8a5` (129,349 bytes) |
| Compiler | unknown |
| Named functions | 51 |
| Named variables | 103 |
| Debug information | stabs: 278 entries |
| Source files named | 7 |

Files: [`ADPCM.IRX/symbols.tsv`](ADPCM.IRX/symbols.tsv), [`ADPCM.IRX/sources.txt`](ADPCM.IRX/sources.txt), [`ADPCM.IRX/types.txt`](ADPCM.IRX/types.txt)

### `MODULES/MTX.IRX`

| | |
|---|---|
| SHA-1 | `8ec92eeeab87ebcb1f257c4d822bf6abacda47c2` (103,006 bytes) |
| Compiler | unknown |
| Named functions | 55 |
| Named variables | 81 |
| Debug information | stabs: 318 entries |
| Source files named | 5 |

Files: [`MTX.IRX/symbols.tsv`](MTX.IRX/symbols.tsv), [`MTX.IRX/sources.txt`](MTX.IRX/sources.txt), [`MTX.IRX/types.txt`](MTX.IRX/types.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
