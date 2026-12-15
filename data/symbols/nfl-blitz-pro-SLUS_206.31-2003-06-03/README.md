# NFL Blitz Pro: Jun 3, 2003 prototype

Original names kept in this prototype's programs: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | NFL Blitz Pro |
| Region | North America (NTSC-U) (from the serial) |
| Serial | SLUS_206.31 |
| Build date | Jun 3, 2003 23:13:42 (as Hidden Palace gives it) |
| Source | [Hidden Palace: NFL Blitz Pro (Jun 3, 2003 prototype)](https://hiddenpalace.org/NFL_Blitz_Pro_(Jun_3,_2003_prototype)); disc image from the Internet Archive item [NFLBlitzProJun32003prototype](https://archive.org/details/NFLBlitzProJun32003prototype), file `NFL Blitz Pro (Jun 3, 2003 prototype).7z` |

## Programs

### `SLUS_206.31`

| | |
|---|---|
| SHA-1 | `fd04476400f3651b8386ce7a250a294fbb5f0fbc` (33,902,692 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2) |
| Named functions | 13,448 |
| Named variables | 6,239 |
| Debug information | DWARF 1: 2,895 types, 10,953 prototypes, 4,526 variables |
| Source files named | 838 |

Files: [`symbols.tsv`](symbols.tsv), [`sources.txt`](sources.txt), [`types.txt`](types.txt)

### `IOP/ENT_CNF.IRX`

| | |
|---|---|
| SHA-1 | `662958af82b86a0ed2a5abf1141810154523f731` (8,292 bytes) |
| Compiler | unknown |
| Named functions | 6 |
| Named variables | 35 |
| Debug information | file names only (.mdebug) |
| Source files named | 3 |

Files: [`ENT_CNF.IRX/symbols.tsv`](ENT_CNF.IRX/symbols.tsv), [`ENT_CNF.IRX/sources.txt`](ENT_CNF.IRX/sources.txt)

### `IOP/EZNETCNF.IRX`

| | |
|---|---|
| SHA-1 | `7b0a4fdeb7d9688ee0f04287269fba6f92a76a1d` (15,402 bytes) |
| Compiler | unknown |
| Named functions | 22 |
| Named variables | 45 |
| Debug information | file names only (.mdebug) |
| Source files named | 5 |

Files: [`EZNETCNF.IRX/symbols.tsv`](EZNETCNF.IRX/symbols.tsv), [`EZNETCNF.IRX/sources.txt`](EZNETCNF.IRX/sources.txt)

### `IOP/MSL.IRX`

| | |
|---|---|
| SHA-1 | `bed4c20394bacbdea3d3c026865384fb2fd15b0e` (109,984 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2_IOP) |
| Named functions | 296 |
| Named variables | 106 |
| Debug information | none |
| Source files named | 0 |

Files: [`MSL.IRX/symbols.tsv`](MSL.IRX/symbols.tsv)

### `IOP/MWFILE.IRX`

| | |
|---|---|
| SHA-1 | `e855a7b740212e6c0f75b1973d6d90cacc9f6c25` (38,240 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2_IOP) |
| Named functions | 91 |
| Named variables | 30 |
| Debug information | none |
| Source files named | 0 |

Files: [`MWFILE.IRX/symbols.tsv`](MWFILE.IRX/symbols.tsv)

### `NETGUI/MODULES/EZMIDI.IRX`

| | |
|---|---|
| SHA-1 | `f6025259987270d3b284e0e089ae34bb635f6310` (60,804 bytes) |
| Compiler | unknown |
| Named functions | 27 |
| Named variables | 61 |
| Debug information | stabs: 236 entries |
| Source files named | 4 |

Files: [`EZMIDI.IRX/symbols.tsv`](EZMIDI.IRX/symbols.tsv), [`EZMIDI.IRX/sources.txt`](EZMIDI.IRX/sources.txt), [`EZMIDI.IRX/types.txt`](EZMIDI.IRX/types.txt)

### `NETGUI/MODULES/USBINIT.IRX`

| | |
|---|---|
| SHA-1 | `7ccb249136530ef3c2371eec71989979636d200a` (2,979 bytes) |
| Compiler | unknown |
| Named functions | 2 |
| Named variables | 9 |
| Debug information | file names only (.mdebug) |
| Source files named | 2 |

Files: [`USBINIT.IRX/symbols.tsv`](USBINIT.IRX/symbols.tsv), [`USBINIT.IRX/sources.txt`](USBINIT.IRX/sources.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
