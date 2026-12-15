# Primal: Dec 21, 2001 prototype

Original names kept in this prototype's programs: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Primal |
| Region | Japan (NTSC-J) (from the serial) |
| Serial | SLPS_123.45 |
| Build date | Dec 21, 2001 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Primal (Dec 21, 2001 prototype)](https://hiddenpalace.org/Primal_(Dec_21,_2001_prototype)); disc image from the Internet Archive item [primal-dec-21-2001](https://archive.org/details/primal-dec-21-2001), file `Primal (Dec 21, 2001).zip` |

## Programs

### `SLPS_123.45`

| | |
|---|---|
| SHA-1 | `16f73560131bdf83622d75eb31e62066e7002287` (70,462,960 bytes) |
| Compiler | unknown |
| Named functions | 10,120 |
| Named variables | 4,356 |
| Debug information | stabs: 101,065 entries |
| Source files named | 504 |

Files: [`symbols.tsv`](symbols.tsv), [`sources.txt`](sources.txt), [`types.txt`](types.txt)

### `IOP.IRX`

| | |
|---|---|
| SHA-1 | `637a0b1a660603b7351c1a367fdbb75d0f23d9f3` (135,072 bytes) |
| Compiler | unknown |
| Named functions | 233 |
| Named variables | 141 |
| Debug information | stabs: 61 entries |
| Source files named | 30 |

Files: [`IOP.IRX/symbols.tsv`](IOP.IRX/symbols.tsv), [`IOP.IRX/sources.txt`](IOP.IRX/sources.txt), [`IOP.IRX/types.txt`](IOP.IRX/types.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
