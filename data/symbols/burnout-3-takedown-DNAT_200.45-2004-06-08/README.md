# Burnout 3: Takedown: Jun 8, 2004 prototype

Original names kept in this prototype's programs: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Burnout 3: Takedown |
| Region | unknown (from the serial) |
| Serial | DNAT_200.45 |
| Build date | Jun 8, 2004 18:20:40 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Burnout 3: Takedown (Jun 8, 2004 prototype)](https://hiddenpalace.org/Burnout_3:_Takedown_(Jun_8,_2004_prototype)); disc image from the Internet Archive item [Burnout3TakedownJun82004prototype](https://archive.org/details/Burnout3TakedownJun82004prototype), file `Burnout 3 - Takedown (Jun 8, 2004 prototype).7z` |

## Programs

### `IOP/B3ROUTE.IRX`

| | |
|---|---|
| SHA-1 | `444b3cc898f54cf90899ee200636d85efb427953` (18,800 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2_IOP) |
| Named functions | 12 |
| Named variables | 29 |
| Debug information | DWARF 1: 8 types, 12 prototypes, 14 variables |
| Source files named | 4 |

Files: [`B3ROUTE.IRX/symbols.tsv`](B3ROUTE.IRX/symbols.tsv), [`B3ROUTE.IRX/sources.txt`](B3ROUTE.IRX/sources.txt), [`B3ROUTE.IRX/types.txt`](B3ROUTE.IRX/types.txt)

### `IOP/DEBUG/SULPHAC.IRX`

| | |
|---|---|
| SHA-1 | `b8e2f5c52a2b5da0635247fa440f8c9c622d7d0a` (63,605 bytes) |
| Compiler | unknown |
| Named functions | 40 |
| Named variables | 129 |
| Debug information | file names only (.mdebug) |
| Source files named | 6 |

Files: [`SULPHAC.IRX/symbols.tsv`](SULPHAC.IRX/symbols.tsv), [`SULPHAC.IRX/sources.txt`](SULPHAC.IRX/sources.txt)

### `IOP/LGKBM.IRX`

| | |
|---|---|
| SHA-1 | `28e9c1f794a0b4cdddf5853f1438d9a1cafa4bcd` (23,060 bytes) |
| Compiler | unknown |
| Named functions | 40 |
| Named variables | 58 |
| Debug information | file names only (.mdebug) |
| Source files named | 8 |

Files: [`LGKBM.IRX/symbols.tsv`](LGKBM.IRX/symbols.tsv), [`LGKBM.IRX/sources.txt`](LGKBM.IRX/sources.txt)

### `IOP/RWA.IRX`

| | |
|---|---|
| SHA-1 | `25bee0f7dcd57d03ee38a3b73d5f08f8bb23138c` (78,672 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2_IOP) |
| Named functions | 182 |
| Named variables | 121 |
| Debug information | none |
| Source files named | 0 |

Files: [`RWA.IRX/symbols.tsv`](RWA.IRX/symbols.tsv)

### `IOP/RWSCOMMS.IRX`

| | |
|---|---|
| SHA-1 | `e9d22e5b5da2c5a80bbea75e68254cc085462a88` (16,768 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2_IOP) |
| Named functions | 10 |
| Named variables | 17 |
| Debug information | DWARF 1: 10 types, 10 prototypes, 9 variables |
| Source files named | 3 |

Files: [`RWSCOMMS.IRX/symbols.tsv`](RWSCOMMS.IRX/symbols.tsv), [`RWSCOMMS.IRX/sources.txt`](RWSCOMMS.IRX/sources.txt), [`RWSCOMMS.IRX/types.txt`](RWSCOMMS.IRX/types.txt)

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
| SHA-1 | `ca45af4f8d22b9f703a52b8a52b450443b71a0e0` (3,123 bytes) |
| Compiler | unknown |
| Named functions | 2 |
| Named variables | 9 |
| Debug information | file names only (.mdebug) |
| Source files named | 3 |

Files: [`USBINIT.IRX/symbols.tsv`](USBINIT.IRX/symbols.tsv), [`USBINIT.IRX/sources.txt`](USBINIT.IRX/sources.txt)

### `NETWORK/DNAS_EU.ELF`

| | |
|---|---|
| SHA-1 | `ba25cb19ab045ac4ed07373157ddf285be370832` (1,715,596 bytes) |
| Compiler | GNU (ee-gcc) |
| Named functions | 2,075 |
| Named variables | 1,473 |
| Debug information | file names only (.mdebug.eabi64) |
| Source files named | 0 |

Files: [`DNAS_EU.ELF/symbols.tsv`](DNAS_EU.ELF/symbols.tsv)

### `NETWORK/DNAS_US.ELF`

| | |
|---|---|
| SHA-1 | `5c0c8d69e628bd2ff2852c45e573fdf0c93ec90f` (1,715,596 bytes) |
| Compiler | GNU (ee-gcc) |
| Named functions | 2,075 |
| Named variables | 1,473 |
| Debug information | file names only (.mdebug.eabi64) |
| Source files named | 0 |

Files: [`DNAS_US.ELF/symbols.tsv`](DNAS_US.ELF/symbols.tsv)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
