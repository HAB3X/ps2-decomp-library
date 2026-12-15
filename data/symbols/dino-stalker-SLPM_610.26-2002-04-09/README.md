# Dino Stalker: Apr 9, 2002 prototype

Original names kept in this prototype's program: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Dino Stalker |
| Region | Japan (NTSC-J) (from the serial) |
| Serial | SLPM_610.26 |
| Build date | Apr 9, 2002 21:21:26 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Dino Stalker (Apr 9, 2002 prototype)](https://hiddenpalace.org/Dino_Stalker_(Apr_9,_2002_prototype)); disc image from the Internet Archive item [DinoStalkerApr92002prototype](https://archive.org/details/DinoStalkerApr92002prototype), file `Dino Stalker (Apr 9, 2002 prototype).7z` |

## Program

`SLPM_610.26` on the disc.

| | |
|---|---|
| SHA-1 | `872dd4eff841ccd790f9d6fdd8647501981184e1` (7,403,978 bytes) |
| Compiler | GNU (ee-gcc) |
| Named functions | 4,809 |
| Named variables | 3,865 |
| Debug information | stabs: 3,295 entries |
| Source files named | 344 |

Files: [`symbols.tsv`](symbols.tsv), [`sources.txt`](sources.txt), [`types.txt`](types.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was streamed out of the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
