# Indigo Prophecy: Jun 24, 2005 prototype

Original names kept in this prototype's program: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Indigo Prophecy |
| Region | North America (NTSC-U) (from the serial) |
| Serial | SLUS_211.96 |
| Build date | Jun 24, 2005 22:28:40 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Indigo Prophecy (Jun 24, 2005 prototype)](https://hiddenpalace.org/Indigo_Prophecy_(Jun_24,_2005_prototype)); disc image from the Internet Archive item [IndigoProphecyJun242005prototype](https://archive.org/details/IndigoProphecyJun242005prototype), file `Indigo Prophecy (Jun 24, 2005 prototype).7z` |

## Program

`XTRA/RUNTIME.ELF` on the disc.

| | |
|---|---|
| SHA-1 | `cef9b95cee6c319c4df700f9d7f31a04928e36c5` (7,752,408 bytes) |
| Compiler | unknown |
| Named functions | 15,762 |
| Named variables | 2,454 |
| Debug information | stabs: 2,286 entries |
| Source files named | 108 |

Files: [`symbols.tsv`](symbols.tsv), [`sources.txt`](sources.txt), [`types.txt`](types.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
