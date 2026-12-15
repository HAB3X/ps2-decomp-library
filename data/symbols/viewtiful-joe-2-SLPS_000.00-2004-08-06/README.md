# Viewtiful Joe 2: Aug 6, 2004 prototype

Original names kept in this prototype's programs: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Viewtiful Joe 2 |
| Region | Japan (NTSC-J) (from the serial) |
| Serial | SLPS_000.00 |
| Build date | Aug 6, 2004 20:06:05 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Viewtiful Joe 2 (Aug 6, 2004 prototype)](https://hiddenpalace.org/Viewtiful_Joe_2_(Aug_6,_2004_prototype)); disc image from the Internet Archive item [ViewtifulJoe2Aug62004prototype](https://archive.org/details/ViewtifulJoe2Aug62004prototype), file `Viewtiful Joe 2 (Aug 6, 2004 prototype).7z` |

## Programs

### `SLPS_000.00`

| | |
|---|---|
| SHA-1 | `65675761667b9fc9355efac001c757582a4fd24b` (8,357,540 bytes) |
| Compiler | unknown |
| Named functions | 5,650 |
| Named variables | 1,814 |
| Debug information | stabs: 13,146 entries |
| Source files named | 603 |

Files: [`symbols.tsv`](symbols.tsv), [`sources.txt`](sources.txt), [`types.txt`](types.txt)

### `DVDPS/MODULES/DSNDDRV.IRX`

| | |
|---|---|
| SHA-1 | `f5d80fcb458a9213076a71829b3c748aedfd3b6e` (492,707 bytes) |
| Compiler | unknown |
| Named functions | 95 |
| Named variables | 20 |
| Debug information | stabs: 389 entries |
| Source files named | 13 |

Files: [`DSNDDRV.IRX/symbols.tsv`](DSNDDRV.IRX/symbols.tsv), [`DSNDDRV.IRX/sources.txt`](DSNDDRV.IRX/sources.txt), [`DSNDDRV.IRX/types.txt`](DSNDDRV.IRX/types.txt)

### `DVDPS/MODULES/DSNDHDD.IRX`

| | |
|---|---|
| SHA-1 | `faba402ee5848f05b31e70eb11ba1d5c806e49b6` (489,267 bytes) |
| Compiler | unknown |
| Named functions | 92 |
| Named variables | 19 |
| Debug information | stabs: 387 entries |
| Source files named | 13 |

Files: [`DSNDHDD.IRX/symbols.tsv`](DSNDHDD.IRX/symbols.tsv), [`DSNDHDD.IRX/sources.txt`](DSNDHDD.IRX/sources.txt), [`DSNDHDD.IRX/types.txt`](DSNDHDD.IRX/types.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
