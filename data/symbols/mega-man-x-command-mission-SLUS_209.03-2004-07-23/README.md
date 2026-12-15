# Mega Man X: Command Mission: Jul 23, 2004 prototype

Original names kept in this prototype's programs: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Mega Man X: Command Mission |
| Region | North America (NTSC-U) (from the serial) |
| Serial | SLUS_209.03 |
| Build date | Jul 23, 2004 21:37:33 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Mega Man X: Command Mission (Jul 23, 2004 prototype)](https://hiddenpalace.org/Mega_Man_X:_Command_Mission_(Jul_23,_2004_prototype)); disc image from the Internet Archive item [MegaManXCommandMissionJul232004prototype](https://archive.org/details/MegaManXCommandMissionJul232004prototype) |

## Programs

### `SLUS_209.03`

| | |
|---|---|
| SHA-1 | `72480464b7535d4693b9ad0e692ea3841f114f30` (21,258,204 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2) |
| Named functions | 6,261 |
| Named variables | 27,418 |
| Debug information | DWARF 1: 1,011 types, 3,576 prototypes, 1,457 variables |
| Source files named | 632 |

Files: [`SLUS_209.03/symbols.tsv`](SLUS_209.03/symbols.tsv), [`SLUS_209.03/sources.txt`](SLUS_209.03/sources.txt), [`SLUS_209.03/types.txt`](SLUS_209.03/types.txt)

### `X8/SLPM_999.99`

| | |
|---|---|
| SHA-1 | `5855fc81e090424aec60de707e99a58dd49d2741` (6,195,076 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2) |
| Named functions | 17,621 |
| Named variables | 10,445 |
| Debug information | none |
| Source files named | 0 |

Files: [`SLPM_999.99/symbols.tsv`](SLPM_999.99/symbols.tsv)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
