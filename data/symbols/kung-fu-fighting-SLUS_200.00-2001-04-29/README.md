# Kung Fu Fighting: Apr 30, 2001 prototype

Original names kept in this prototype's program: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Kung Fu Fighting |
| Region | North America (NTSC-U) (from the serial) |
| Serial | SLUS_200.00 |
| Build date | Apr 29, 2001 17:42:46 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Kung Fu Fighting (Apr 30, 2001 prototype)](https://hiddenpalace.org/Kung_Fu_Fighting_(Apr_30,_2001_prototype)); disc image from the Internet Archive item [KungFuFighting20010501](https://archive.org/details/KungFuFighting20010501), file `Kung-Fu_Fighting-2001-05-01.7z` |

## Program

`SLUS_200.00` on the disc.

| | |
|---|---|
| SHA-1 | `26d115754126e075d58c9490823f29ed62477f92` (2,556,227 bytes) |
| Compiler | unknown |
| Named functions | 2,682 |
| Named variables | 952 |
| Debug information | stabs: 5,580 entries |
| Source files named | 380 |

Files: [`symbols.tsv`](symbols.tsv), [`sources.txt`](sources.txt), [`types.txt`](types.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
