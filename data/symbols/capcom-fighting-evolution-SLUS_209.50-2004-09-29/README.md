# Capcom Fighting Evolution: Sep 29, 2004 prototype

Original names kept in this prototype's program: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Capcom Fighting Evolution |
| Region | North America (NTSC-U) (from the serial) |
| Serial | SLUS_209.50 |
| Build date | Sep 29, 2004 09:36:34 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Capcom Fighting Evolution (Sep 29, 2004 prototype)](https://hiddenpalace.org/Capcom_Fighting_Evolution_(Sep_29,_2004_prototype)); disc image from the Internet Archive item [CapcomFightingEvolutionSep292004prototype](https://archive.org/details/CapcomFightingEvolutionSep292004prototype), file `Capcom Fighting Evolution (Sep 29, 2004 prototype).7z` |

## Program

`SLUS_209.50` on the disc.

| | |
|---|---|
| SHA-1 | `af0adf3041c4e6c324750aee11d0ab6bc8eff6bc` (10,608,396 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2) |
| Named functions | 8,794 |
| Named variables | 5,213 |
| Debug information | DWARF 1: 690 types, 5,221 prototypes, 1,258 variables |
| Source files named | 280 |

Files: [`symbols.tsv`](symbols.tsv), [`sources.txt`](sources.txt), [`types.txt`](types.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was streamed out of the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
