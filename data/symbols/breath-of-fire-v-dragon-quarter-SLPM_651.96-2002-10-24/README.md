# Breath of Fire V: Dragon Quarter: Oct 24, 2002 prototype

Original names kept in this prototype's programs: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Breath of Fire V: Dragon Quarter |
| Region | Japan (NTSC-J) (from the serial) |
| Serial | SLPM_651.96 |
| Build date | Oct 24, 2002 10:33:54 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Breath of Fire V: Dragon Quarter (Oct 24, 2002 prototype)](https://hiddenpalace.org/Breath_of_Fire_V:_Dragon_Quarter_(Oct_24,_2002_prototype)); disc image from the Internet Archive item [BreathofFireVDragonQuarterOct242002prototype](https://archive.org/details/BreathofFireVDragonQuarterOct242002prototype), file `Breath of Fire V - Dragon Quarter (Oct 24, 2002 prototype).7z` |

## Programs

### `SLPM_651.96`

| | |
|---|---|
| SHA-1 | `7f49892ad6226f183c23f72fda1409ab56152750` (26,116,492 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2) |
| Named functions | 10,114 |
| Named variables | 9,074 |
| Debug information | DWARF 1: 2,963 types, 8,924 prototypes, 2,150 variables |
| Source files named | 564 |

Files: [`symbols.tsv`](symbols.tsv), [`sources.txt`](sources.txt), [`types.txt`](types.txt)

### `IMAGE/MODULES/IOPMEM.IRX`

| | |
|---|---|
| SHA-1 | `d823f35cdc899c0bc28213d09666875bf19ec516` (2,426 bytes) |
| Compiler | unknown |
| Named functions | 1 |
| Named variables | 7 |
| Debug information | file names only (.mdebug) |
| Source files named | 2 |

Files: [`IOPMEM.IRX/symbols.tsv`](IOPMEM.IRX/symbols.tsv), [`IOPMEM.IRX/sources.txt`](IOPMEM.IRX/sources.txt)

### `IMAGE/MODULES/SNDDRV.IRX`

| | |
|---|---|
| SHA-1 | `ee90c51ccf9fd7bfa850149cc501b9a2c652bf91` (146,354 bytes) |
| Compiler | unknown |
| Named functions | 163 |
| Named variables | 198 |
| Debug information | file names only (.mdebug) |
| Source files named | 9 |

Files: [`SNDDRV.IRX/symbols.tsv`](SNDDRV.IRX/symbols.tsv), [`SNDDRV.IRX/sources.txt`](SNDDRV.IRX/sources.txt)

### `IMAGE/MODULES/USBMOUSE.IRX`

| | |
|---|---|
| SHA-1 | `fd2f4972f7b9531bac43e031baa081c439090063` (13,521 bytes) |
| Compiler | unknown |
| Named functions | 15 |
| Named variables | 30 |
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
