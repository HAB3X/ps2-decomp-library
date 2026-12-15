# Red Dead Revolver: Jan 15, 2002 prototype

Original names kept in this prototype's program: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Red Dead Revolver |
| Region | Japan (NTSC-J) (from the serial) |
| Serial | SCPS_666.66 |
| Build date | Jan 15, 2002 20:57:27 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Red Dead Revolver (Jan 15, 2002 prototype)](https://hiddenpalace.org/Red_Dead_Revolver_(Jan_15,_2002_prototype)); disc image from the Internet Archive item [red-dead-revolver-jan-15-2002-prototype.-7z_202507](https://archive.org/details/red-dead-revolver-jan-15-2002-prototype.-7z_202507), file `Red_Dead_Revolver_(Jan_15,_2002_prototype).7z` |

## Program

`SYSTEM/AUDIO.IRX` on the disc.

| | |
|---|---|
| SHA-1 | `1f06a89e5ffdb9f5707fb99d187d881ddf9ac1d3` (178,436 bytes) |
| Compiler | unknown |
| Named functions | 80 |
| Named variables | 160 |
| Debug information | stabs: 492 entries |
| Source files named | 6 |

Files: [`symbols.tsv`](symbols.tsv), [`sources.txt`](sources.txt), [`types.txt`](types.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
