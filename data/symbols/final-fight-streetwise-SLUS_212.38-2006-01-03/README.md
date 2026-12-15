# Final Fight: Streetwise: Jan 3, 2006 prototype

Original names kept in this prototype's program: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Final Fight: Streetwise |
| Region | North America (NTSC-U) (from the serial) |
| Serial | SLUS_212.38 |
| Build date | Jan 3, 2006 16:54:11 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Final Fight: Streetwise (Jan 3, 2006 prototype)](https://hiddenpalace.org/Final_Fight:_Streetwise_(Jan_3,_2006_prototype)); disc image from the Internet Archive item [FinalFightStreetwiseJan32006prototype](https://archive.org/details/FinalFightStreetwiseJan32006prototype), file `Final Fight - Streetwise (Jan 3, 2006 prototype).7z` |

## Program

`PSXIRX/STREAM.IRX` on the disc.

| | |
|---|---|
| SHA-1 | `491681b0813ed2fde83ee8afcfeaba3407716bac` (354,528 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2_IOP) |
| Named functions | 232 |
| Named variables | 483 |
| Debug information | DWARF 1: 22 types, 231 prototypes, 186 variables |
| Source files named | 4 |

Files: [`symbols.tsv`](symbols.tsv), [`sources.txt`](sources.txt), [`types.txt`](types.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
