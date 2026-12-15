# Shadow of Rome: Oct 5, 2004 prototype

Original names kept in this prototype's program: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Shadow of Rome |
| Region | North America (NTSC-U) (from the serial) |
| Serial | SLUS_209.02 |
| Build date | Oct 5, 2004 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Shadow of Rome (Oct 5, 2004 prototype)](https://hiddenpalace.org/Shadow_of_Rome_(Oct_5,_2004_prototype)); disc image from the Internet Archive item [shadow-of-rome-2004-10-05-sony-playstation-2-prototype](https://archive.org/details/shadow-of-rome-2004-10-05-sony-playstation-2-prototype) |

## Program

`SLUS_209.02` on the disc.

| | |
|---|---|
| SHA-1 | `7e10506196a20d27291df7bc6b7e6b27545a88ef` (48,367,156 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2) |
| Named functions | 8,040 |
| Named variables | 8,125 |
| Debug information | DWARF 1: 1,042 types, 7,016 prototypes, 1,517 variables |
| Source files named | 606 |

Files: [`symbols.tsv`](symbols.tsv), [`sources.txt`](sources.txt), [`types.txt`](types.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
