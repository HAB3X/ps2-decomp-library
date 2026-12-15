# Beat Down: Fists of Vengeance: May 11, 2005 prototype

Original names kept in this prototype's program: every named function and variable with its address and size.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Beat Down: Fists of Vengeance |
| Region | Japan (NTSC-J) (from the serial) |
| Serial | SLPS_999.99 |
| Build date | May 11, 2005 23:44:51 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Beat Down: Fists of Vengeance (May 11, 2005 prototype)](https://hiddenpalace.org/Beat_Down:_Fists_of_Vengeance_(May_11,_2005_prototype)); disc image from the Internet Archive item [BeatDownFistsofVengeanceMay112005prototype](https://archive.org/details/BeatDownFistsofVengeanceMay112005prototype), file `Beat Down - Fists of Vengeance (May 11, 2005 prototype).7z` |

## Program

`SLPS_999.99` on the disc.

| | |
|---|---|
| SHA-1 | `8f983f9acf40749d6e08dc9f41b9afb8984b6dbb` (6,556,220 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2) |
| Named functions | 6,479 |
| Named variables | 22,585 |
| Debug information | none |
| Source files named | 0 |

Files: [`symbols.tsv`](symbols.tsv)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
