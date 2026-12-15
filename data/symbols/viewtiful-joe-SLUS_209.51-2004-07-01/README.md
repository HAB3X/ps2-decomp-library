# Viewtiful Joe: Jul 1, 2004 prototype

Original names kept in this prototype's program: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Viewtiful Joe |
| Region | North America (NTSC-U) (from the serial) |
| Serial | SLUS_209.51 |
| Build date | Jul 1, 2004 16:43:18 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Viewtiful Joe (Jul 1, 2004 prototype)](https://hiddenpalace.org/Viewtiful_Joe_(Jul_1,_2004_prototype)); disc image from the Internet Archive item [ViewtifulJoeUSABeta](https://archive.org/details/ViewtifulJoeUSABeta) |

## Program

`SLUS_209.51` on the disc.

| | |
|---|---|
| SHA-1 | `a2093690d558dd594dd576502eceeac77e9f8500` (8,495,972 bytes) |
| Compiler | unknown |
| Named functions | 5,343 |
| Named variables | 2,103 |
| Debug information | stabs: 12,495 entries |
| Source files named | 630 |

Files: [`symbols.tsv`](symbols.tsv), [`sources.txt`](sources.txt), [`types.txt`](types.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
