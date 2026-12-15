# Auto Modellista: Dec 10, 2002 prototype

Original names kept in this prototype's program: every named function and variable with its address and size, the source files it was built from.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Auto Modellista |
| Region | North America (NTSC-U) (from the serial) |
| Serial | SLUS_204.98 |
| Build date | Dec 10, 2002 1:08:08 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Auto Modellista (Dec 10, 2002 prototype)](https://hiddenpalace.org/Auto_Modellista_(Dec_10,_2002_prototype)) |

## Program

`SLUS_204.98` on the disc.

| | |
|---|---|
| SHA-1 | `6a485cb77a8fe3343dfa48e83af5ced7662a1250` (5,136,964 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2) |
| Named functions | 11,193 |
| Named variables | 11,160 |
| Debug information | none |
| Source files named | 0 |

Files: [`symbols.tsv`](symbols.tsv)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
