# Devil Kings: Apr 29, 2005 prototype

Original names kept in this prototype's programs: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Devil Kings |
| Region | Japan (NTSC-J) (from the serial) |
| Serial | SLPM_660.58 |
| Build date | Apr 29, 2005 12:45:54 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Devil Kings (Apr 29, 2005 prototype)](https://hiddenpalace.org/Devil_Kings_(Apr_29,_2005_prototype)); disc image from the Internet Archive item [DevilKingsApr292005prototype](https://archive.org/details/DevilKingsApr292005prototype), file `Devil Kings (Apr 29, 2005 prototype).7z` |

## Programs

### `SLPM_660.58`

| | |
|---|---|
| SHA-1 | `d0c7445c03b9f74c3d945f39ef62b26f6fe2817f` (4,274,828 bytes) |
| Compiler | GNU (ee-gcc) |
| Named functions | 9,015 |
| Named variables | 1,629 |
| Debug information | stabs: 967 entries |
| Source files named | 248 |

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

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
