# Twisted Metal: Black: Apr 12, 2001 prototype

Original names kept in this prototype's programs: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Twisted Metal: Black |
| Region | Japan (NTSC-J) (from the serial) |
| Serial | SLPS_200.01 |
| Build date | Apr 12, 2001 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Twisted Metal: Black (Apr 12, 2001 prototype)](https://hiddenpalace.org/Twisted_Metal:_Black_(Apr_12,_2001_prototype)); disc image from the Internet Archive item [TwistedMetalBlack20010412](https://archive.org/details/TwistedMetalBlack20010412), file `Twisted_Metal-Black-2001-04-12.7z` |

## Programs

### `SLPS_200.01`

| | |
|---|---|
| SHA-1 | `b9b0d4d34e319d3f5ebb1722b552bb1c92ef35d2` (7,701,616 bytes) |
| Compiler | unknown |
| Named functions | 3,835 |
| Named variables | 2,285 |
| Debug information | stabs: 1,717 entries |
| Source files named | 271 |

Files: [`symbols.tsv`](symbols.tsv), [`sources.txt`](sources.txt), [`types.txt`](types.txt)

### `MOD/USBKEYBD.IRX`

| | |
|---|---|
| SHA-1 | `13d1bf9c1703a8fde16b56ccb2ee144ac5bb8edf` (35,266 bytes) |
| Compiler | unknown |
| Named functions | 16 |
| Named variables | 28 |
| Debug information | stabs: 128 entries |
| Source files named | 2 |

Files: [`USBKEYBD.IRX/symbols.tsv`](USBKEYBD.IRX/symbols.tsv), [`USBKEYBD.IRX/sources.txt`](USBKEYBD.IRX/sources.txt), [`USBKEYBD.IRX/types.txt`](USBKEYBD.IRX/types.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
