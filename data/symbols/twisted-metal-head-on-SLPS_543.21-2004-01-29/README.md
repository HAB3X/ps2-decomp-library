# Twisted Metal: Head On: Jan 29, 2004 prototype

Original names kept in this prototype's program: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Twisted Metal: Head On |
| Region | Japan (NTSC-J) (from the serial) |
| Serial | SLPS_543.21 |
| Build date | Jan 29, 2004 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Twisted Metal: Head On (Jan 29, 2004 prototype)](https://hiddenpalace.org/Twisted_Metal:_Head_On_(Jan_29,_2004_prototype)); disc image from the Internet Archive item [TwistedMetalHeadOn20040129](https://archive.org/details/TwistedMetalHeadOn20040129), file `Twisted_Metal-Head_On-2004-01-29.7z` |

## Program

`SLPS_543.21` on the disc.

| | |
|---|---|
| SHA-1 | `8fc30cf91e13df7f7d56640b0ea285634d31b966` (3,251,688 bytes) |
| Compiler | GNU (ee-gcc) |
| Named functions | 7,967 |
| Named variables | 2,592 |
| Debug information | stabs: 1,195 entries |
| Source files named | 136 |

Files: [`symbols.tsv`](symbols.tsv), [`sources.txt`](sources.txt), [`types.txt`](types.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
