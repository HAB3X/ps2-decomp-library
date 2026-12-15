# Capcom Fighting Evolution: Sep 8, 2004 prototype

Original names kept in this prototype's programs: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Capcom Fighting Evolution |
| Region | North America (NTSC-U) (from the serial) |
| Serial | SLUS_209.50 |
| Build date | Sep 8, 2004 11:35:36 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Capcom Fighting Evolution (Sep 8, 2004 prototype)](https://hiddenpalace.org/Capcom_Fighting_Evolution_(Sep_8,_2004_prototype)); disc image from the Internet Archive item [CapcomFightingEvolutionSep82004prototype](https://archive.org/details/CapcomFightingEvolutionSep82004prototype), file `Capcom Fighting Evolution (Sep 8, 2004 prototype).7z` |

## Programs

### `MODULES/CRI_ADXI.IRX`

| | |
|---|---|
| SHA-1 | `aa5bee401bfea8afb2f3cca0b565e1ebb5819bfb` (113,455 bytes) |
| Compiler | unknown |
| Named functions | 270 |
| Named variables | 137 |
| Debug information | file names only (.mdebug) |
| Source files named | 23 |

Files: [`CRI_ADXI.IRX/symbols.tsv`](CRI_ADXI.IRX/symbols.tsv), [`CRI_ADXI.IRX/sources.txt`](CRI_ADXI.IRX/sources.txt)

### `MODULES/CSELIB00.IRX`

| | |
|---|---|
| SHA-1 | `f1ba9bb82b69ef137352d8ebd9a2a9c3b6e300ae` (140,720 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2_IOP) |
| Named functions | 118 |
| Named variables | 99 |
| Debug information | DWARF 1: 65 types, 118 prototypes, 69 variables |
| Source files named | 21 |

Files: [`CSELIB00.IRX/symbols.tsv`](CSELIB00.IRX/symbols.tsv), [`CSELIB00.IRX/sources.txt`](CSELIB00.IRX/sources.txt), [`CSELIB00.IRX/types.txt`](CSELIB00.IRX/types.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
