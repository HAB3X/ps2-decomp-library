# Legacy of Kain: Soul Reaver 2: Jul 17, 2001 prototype

Original names kept in this prototype's programs: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Legacy of Kain: Soul Reaver 2 |
| Region | North America (NTSC-U) (from the serial) |
| Serial | SLUS_201.65 |
| Build date | Jul 17, 2001 03:55:12 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Legacy of Kain: Soul Reaver 2 (Jul 17, 2001 prototype)](https://hiddenpalace.org/Legacy_of_Kain:_Soul_Reaver_2_(Jul_17,_2001_prototype)); disc image from the Internet Archive item [LegacyofKainSoulReaver2Jul172001prototype](https://archive.org/details/LegacyofKainSoulReaver2Jul172001prototype), file `Legacy of Kain - Soul Reaver 2 (Jul 17, 2001 prototype).7z` |

## Programs

### `SLUS_201.65`

| | |
|---|---|
| SHA-1 | `0cddcb744f7b8f21b8afb1a0493f27845562d770` (8,956,415 bytes) |
| Compiler | unknown |
| Named functions | 4,419 |
| Named variables | 943 |
| Debug information | stabs: 32,966 entries |
| Source files named | 247 |

Files: [`symbols.tsv`](symbols.tsv), [`sources.txt`](sources.txt), [`types.txt`](types.txt)

### `MODULES/CDLOADER.IRX`

| | |
|---|---|
| SHA-1 | `ba9ea88fab1f5a6906109377467aa035481e5e6f` (45,434 bytes) |
| Compiler | unknown |
| Named functions | 20 |
| Named variables | 59 |
| Debug information | stabs: 216 entries |
| Source files named | 2 |

Files: [`CDLOADER.IRX/symbols.tsv`](CDLOADER.IRX/symbols.tsv), [`CDLOADER.IRX/sources.txt`](CDLOADER.IRX/sources.txt), [`CDLOADER.IRX/types.txt`](CDLOADER.IRX/types.txt)

### `MODULES/IMEMMAN.IRX`

| | |
|---|---|
| SHA-1 | `73498fc5c7cfcd615ed48d20985e186f16b8a232` (14,276 bytes) |
| Compiler | unknown |
| Named functions | 3 |
| Named variables | 22 |
| Debug information | stabs: 94 entries |
| Source files named | 2 |

Files: [`IMEMMAN.IRX/symbols.tsv`](IMEMMAN.IRX/symbols.tsv), [`IMEMMAN.IRX/sources.txt`](IMEMMAN.IRX/sources.txt), [`IMEMMAN.IRX/types.txt`](IMEMMAN.IRX/types.txt)

### `MODULES/IOPSND.IRX`

| | |
|---|---|
| SHA-1 | `7ba9d4d7519fd87226bee0311c425da8b6d5e660` (19,136 bytes) |
| Compiler | unknown |
| Named functions | 3 |
| Named variables | 35 |
| Debug information | stabs: 102 entries |
| Source files named | 2 |

Files: [`IOPSND.IRX/symbols.tsv`](IOPSND.IRX/symbols.tsv), [`IOPSND.IRX/sources.txt`](IOPSND.IRX/sources.txt), [`IOPSND.IRX/types.txt`](IOPSND.IRX/types.txt)

### `MODULES/ISNDSTRM.IRX`

| | |
|---|---|
| SHA-1 | `73848a4c4fa5025ba741e4d0de730bb8fa69a332` (20,127 bytes) |
| Compiler | unknown |
| Named functions | 6 |
| Named variables | 27 |
| Debug information | stabs: 116 entries |
| Source files named | 2 |

Files: [`ISNDSTRM.IRX/symbols.tsv`](ISNDSTRM.IRX/symbols.tsv), [`ISNDSTRM.IRX/sources.txt`](ISNDSTRM.IRX/sources.txt), [`ISNDSTRM.IRX/types.txt`](ISNDSTRM.IRX/types.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
