# Devil Kings: Aug 6, 2005 prototype

Original names kept in this prototype's programs: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Devil Kings |
| Region | North America (NTSC-U) (from the serial) |
| Serial | SLUS_212.97 |
| Build date | Aug 6, 2005 18:09:12 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Devil Kings (Aug 6, 2005 prototype)](https://hiddenpalace.org/Devil_Kings_(Aug_6,_2005_prototype)); disc image from the Internet Archive item [DevilKingsAug62005prototype](https://archive.org/details/DevilKingsAug62005prototype), file `Devil Kings (Aug 6, 2005 prototype).7z` |

## Programs

### `SLUS_212.97`

| | |
|---|---|
| SHA-1 | `bf8d634a91ce3c677295bfa1a3689abc1264f81f` (28,826,088 bytes) |
| Compiler | GNU (ee-gcc) |
| Named functions | 9,462 |
| Named variables | 1,671 |
| Debug information | stabs: 44,181 entries |
| Source files named | 393 |

Files: [`symbols.tsv`](symbols.tsv), [`sources.txt`](sources.txt), [`types.txt`](types.txt)

### `LINKDATA/MODULES/CSEALPHA.IRX`

| | |
|---|---|
| SHA-1 | `289ac5a9494f2305e162e03675ac5237dbcac96b` (50,256 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2_IOP) |
| Named functions | 125 |
| Named variables | 136 |
| Debug information | none |
| Source files named | 0 |

Files: [`CSEALPHA.IRX/symbols.tsv`](CSEALPHA.IRX/symbols.tsv)

### `LINKDATA/MODULES/USBKEYBD.IRX`

| | |
|---|---|
| SHA-1 | `6fb8adb2dd8cfad4f660cf4142fd888f33283277` (41,188 bytes) |
| Compiler | unknown |
| Named functions | 18 |
| Named variables | 4 |
| Debug information | stabs: 145 entries |
| Source files named | 1 |

Files: [`USBKEYBD.IRX/symbols.tsv`](USBKEYBD.IRX/symbols.tsv), [`USBKEYBD.IRX/sources.txt`](USBKEYBD.IRX/sources.txt), [`USBKEYBD.IRX/types.txt`](USBKEYBD.IRX/types.txt)

### `LINKDATA/MODULES/USBMOUSE.IRX`

| | |
|---|---|
| SHA-1 | `9a9145977631f535c25b125279390fa53b4aba6c` (16,456 bytes) |
| Compiler | unknown |
| Named functions | 16 |
| Named variables | 36 |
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
