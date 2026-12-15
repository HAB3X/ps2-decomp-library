# Giants: Citizen Kabuto: Sep 19, 2001 prototype

Original names kept in this prototype's program: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Giants: Citizen Kabuto |
| Region | North America (NTSC-U) (from the serial) |
| Serial | SLUS_201.78 |
| Build date | Sep 19, 2001 11:28:29 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Giants: Citizen Kabuto (Sep 19, 2001 prototype)](https://hiddenpalace.org/Giants:_Citizen_Kabuto_(Sep_19,_2001_prototype)); disc image from the Internet Archive item [GiantsCitizenKabutoSep192001prototype](https://archive.org/details/GiantsCitizenKabutoSep192001prototype), file `Giants - Citizen Kabuto (Sep 19, 2001 prototype).7z` |

## Program

`SLUS_201.78` on the disc.

| | |
|---|---|
| SHA-1 | `44607eef9ce5211d5c2e983fed58028bd3dfefb3` (4,041,488 bytes) |
| Compiler | unknown |
| Named functions | 4,769 |
| Named variables | 1,747 |
| Debug information | stabs: 1,550 entries |
| Source files named | 322 |

Files: [`symbols.tsv`](symbols.tsv), [`sources.txt`](sources.txt), [`types.txt`](types.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
