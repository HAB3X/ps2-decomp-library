# Onimusha: Dawn of Dreams: Dec 7, 2005 prototype

Original names kept in this prototype's program: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Onimusha: Dawn of Dreams |
| Region | North America (NTSC-U) (from the serial) |
| Serial | SLUS_213.62 |
| Build date | Dec 7, 2005 09:59:34 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Onimusha: Dawn of Dreams (Dec 7, 2005 prototype)](https://hiddenpalace.org/Onimusha:_Dawn_of_Dreams_(Dec_7,_2005_prototype)); disc image from the Internet Archive item [OnimushaDawnofDreamsDec72005prototype](https://archive.org/details/OnimushaDawnofDreamsDec72005prototype), file `Onimusha - Dawn of Dreams (Dec 7, 2005 prototype).7z` |

## Program

`SLUS_213.62` on the disc.

| | |
|---|---|
| SHA-1 | `d93a744cb0e008b0253b74ac52ae9b26ee124a3a` (51,070,292 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2) |
| Named functions | 12,165 |
| Named variables | 23,933 |
| Debug information | DWARF 1: 1,779 types, 7,796 prototypes, 1,945 variables |
| Source files named | 557 |

Files: [`symbols.tsv`](symbols.tsv), [`sources.txt`](sources.txt), [`types.txt`](types.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was streamed out of the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
