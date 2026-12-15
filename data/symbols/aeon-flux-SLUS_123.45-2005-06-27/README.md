# Aeon Flux: Jun 27, 2005 prototype

Original names kept in this prototype's program: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Aeon Flux |
| Region | North America (NTSC-U) (from the serial) |
| Serial | SLUS_123.45 |
| Build date | Jun 27, 2005 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Aeon Flux (Jun 27, 2005 prototype)](https://hiddenpalace.org/Aeon_Flux_(Jun_27,_2005_prototype)); disc image from the Internet Archive item [AeonFlux20050627](https://archive.org/details/AeonFlux20050627), file `Aeon_Flux-2005-06-27.7z` |

## Program

`SLUS_123.45` on the disc.

| | |
|---|---|
| SHA-1 | `72ac301969a1bb9ceb9eeb75404d2f0fa179a296` (9,330,081 bytes) |
| Compiler | GNU (ee-gcc) |
| Named functions | 14,467 |
| Named variables | 4,169 |
| Debug information | stabs: 1,877 entries |
| Source files named | 859 |

Files: [`symbols.tsv`](symbols.tsv), [`sources.txt`](sources.txt), [`types.txt`](types.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
