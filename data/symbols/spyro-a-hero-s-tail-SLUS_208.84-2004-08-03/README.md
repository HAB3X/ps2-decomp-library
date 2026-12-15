# Spyro: A Hero's Tail: Aug 3, 2004 prototype

Original names kept in this prototype's programs: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Spyro: A Hero's Tail |
| Region | North America (NTSC-U) (from the serial) |
| Serial | SLUS_208.84 |
| Build date | Aug 3, 2004 20:46:16 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Spyro: A Hero's Tail (Aug 3, 2004 prototype)](https://hiddenpalace.org/Spyro:_A_Hero's_Tail_(Aug_3,_2004_prototype)); disc image from the Internet Archive item [SpyroAHerosTailAug32004prototype](https://archive.org/details/SpyroAHerosTailAug32004prototype), file `Spyro - A Hero's Tail (Aug 3, 2004 prototype).7z` |

## Programs

### `SLUS_208.84`

| | |
|---|---|
| SHA-1 | `ba399e73c921c1392a194a8845c7cb7da19b61d9` (47,219,256 bytes) |
| Compiler | unknown |
| Named functions | 14,299 |
| Named variables | 2,688 |
| Debug information | stabs: 58,366 entries |
| Source files named | 255 |

Files: [`symbols.tsv`](symbols.tsv), [`sources.txt`](sources.txt), [`types.txt`](types.txt)

### `SLPS_999.99`

| | |
|---|---|
| SHA-1 | `e841d9b710c5e857fba3c1448af901bb333aecbc` (46,759,872 bytes) |
| Compiler | unknown |
| Named functions | 14,277 |
| Named variables | 2,674 |
| Debug information | stabs: 57,943 entries |
| Source files named | 254 |

Files: [`SLPS_999.99/symbols.tsv`](SLPS_999.99/symbols.tsv), [`SLPS_999.99/sources.txt`](SLPS_999.99/sources.txt), [`SLPS_999.99/types.txt`](SLPS_999.99/types.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
