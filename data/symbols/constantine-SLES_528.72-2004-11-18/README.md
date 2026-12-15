# Constantine: Nov 18, 2004 prototype

Original names kept in this prototype's program: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Constantine |
| Region | Europe (PAL) (from the serial) |
| Serial | SLES_528.72 |
| Build date | Nov 18, 2004 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Constantine (Nov 18, 2004 prototype)](https://hiddenpalace.org/Constantine_(Nov_18,_2004_prototype)); disc image from the Internet Archive item [constantine-review-code](https://archive.org/details/constantine-review-code), file `ConstantineReviewCode.zip` |

## Program

`SLES_528.72` on the disc.

| | |
|---|---|
| SHA-1 | `a3219a1d4ae69047a55dcf383f0924235411eeb2` (5,850,696 bytes) |
| Compiler | unknown |
| Named functions | 14,270 |
| Named variables | 3,049 |
| Debug information | stabs: 854 entries |
| Source files named | 87 |

Files: [`symbols.tsv`](symbols.tsv), [`sources.txt`](sources.txt), [`types.txt`](types.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
