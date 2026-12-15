# Shadow of Rome: Jul 9, 2004 prototype

Original names kept in this prototype's programs: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Shadow of Rome |
| Region | North America (NTSC-U) (from the serial) |
| Serial | SLUS_209.02 |
| Build date | Jul 9, 2004 13:45:06 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Shadow of Rome (Jul 9, 2004 prototype)](https://hiddenpalace.org/Shadow_of_Rome_(Jul_9,_2004_prototype)); disc image from the Internet Archive item [ShadowofRomeJul92004prototype](https://archive.org/details/ShadowofRomeJul92004prototype), file `Shadow of Rome (Jul 9, 2004 prototype).7z` |

## Programs

### `SLUS_209.02`

| | |
|---|---|
| SHA-1 | `d4a690a4cf50a72854ea38250c4dbb5f13e6fad5` (42,369,900 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2) |
| Named functions | 7,470 |
| Named variables | 7,000 |
| Debug information | DWARF 1: 1,009 types, 6,489 prototypes, 1,405 variables |
| Source files named | 582 |

Files: [`symbols.tsv`](symbols.tsv), [`sources.txt`](sources.txt), [`types.txt`](types.txt)

### `MODULES/CMS_IOP.IRX`

| | |
|---|---|
| SHA-1 | `7675c130743e95107afdafff24de54220e27b26b` (25,056 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2_IOP) |
| Named functions | 15 |
| Named variables | 15 |
| Debug information | DWARF 1: 14 types, 15 prototypes, 12 variables |
| Source files named | 3 |

Files: [`CMS_IOP.IRX/symbols.tsv`](CMS_IOP.IRX/symbols.tsv), [`CMS_IOP.IRX/sources.txt`](CMS_IOP.IRX/sources.txt), [`CMS_IOP.IRX/types.txt`](CMS_IOP.IRX/types.txt)

### `MODULES/CRI_ADXI.IRX`

| | |
|---|---|
| SHA-1 | `27b828498e5c17b68eb635779788e8d591429479` (226,446 bytes) |
| Compiler | unknown |
| Named functions | 241 |
| Named variables | 108 |
| Debug information | stabs: 554 entries |
| Source files named | 22 |

Files: [`CRI_ADXI.IRX/symbols.tsv`](CRI_ADXI.IRX/symbols.tsv), [`CRI_ADXI.IRX/sources.txt`](CRI_ADXI.IRX/sources.txt), [`CRI_ADXI.IRX/types.txt`](CRI_ADXI.IRX/types.txt)

### `MODULES/IOPFREE.IRX`

| | |
|---|---|
| SHA-1 | `181c20eeeebee110cd22a81890b76116f86b4402` (1,936 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2_IOP) |
| Named functions | 1 |
| Named variables | 1 |
| Debug information | DWARF 1: 0 types, 1 prototypes, 0 variables |
| Source files named | 2 |

Files: [`IOPFREE.IRX/symbols.tsv`](IOPFREE.IRX/symbols.tsv), [`IOPFREE.IRX/sources.txt`](IOPFREE.IRX/sources.txt), [`IOPFREE.IRX/types.txt`](IOPFREE.IRX/types.txt)

### `MODULES/SNDDRVHD.IRX`

| | |
|---|---|
| SHA-1 | `3a96a3b455fb8aaa761203f08c354e3158861c80` (44,144 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2_IOP) |
| Named functions | 75 |
| Named variables | 93 |
| Debug information | none |
| Source files named | 0 |

Files: [`SNDDRVHD.IRX/symbols.tsv`](SNDDRVHD.IRX/symbols.tsv)

### `MODULES/SNDDRVHL.IRX`

| | |
|---|---|
| SHA-1 | `1e95eb7c664ca437cf288b765a4eb6084f7187c4` (141,472 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2_IOP) |
| Named functions | 71 |
| Named variables | 163 |
| Debug information | DWARF 1: 45 types, 71 prototypes, 70 variables |
| Source files named | 7 |

Files: [`SNDDRVHL.IRX/symbols.tsv`](SNDDRVHL.IRX/symbols.tsv), [`SNDDRVHL.IRX/sources.txt`](SNDDRVHL.IRX/sources.txt), [`SNDDRVHL.IRX/types.txt`](SNDDRVHL.IRX/types.txt)

### `MODULES/USBMOUSE.IRX`

| | |
|---|---|
| SHA-1 | `e44003c30f4a174d265e2fa3dd7ae91b6f843ac0` (11,528 bytes) |
| Compiler | unknown |
| Named functions | 15 |
| Named variables | 26 |
| Debug information | file names only (.mdebug) |
| Source files named | 2 |

Files: [`USBMOUSE.IRX/symbols.tsv`](USBMOUSE.IRX/symbols.tsv), [`USBMOUSE.IRX/sources.txt`](USBMOUSE.IRX/sources.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
