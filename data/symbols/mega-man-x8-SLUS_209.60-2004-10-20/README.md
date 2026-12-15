# Mega Man X8: Oct 20, 2004 prototype

Original names kept in this prototype's program: every named function and variable with its address and size, the source files it was built from.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Mega Man X8 |
| Region | North America (NTSC-U) (from the serial) |
| Serial | SLUS_209.60 |
| Build date | Oct 20, 2004 09:31:09 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Mega Man X8 (Oct 20, 2004 prototype)](https://hiddenpalace.org/Mega_Man_X8_(Oct_20,_2004_prototype)); disc image from the Internet Archive item [MegaManX8Oct202004prototype](https://archive.org/details/MegaManX8Oct202004prototype), file `Mega Man X8 (Oct 20, 2004 prototype).7z` |

## Program

`SLUS_209.60` on the disc.

| | |
|---|---|
| SHA-1 | `87d20aaaed488c356a8a353bfff0e444029c7359` (9,233,092 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2) |
| Named functions | 22,825 |
| Named variables | 14,264 |
| Debug information | none |
| Source files named | 0 |

Files: [`symbols.tsv`](symbols.tsv)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was streamed out of the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
