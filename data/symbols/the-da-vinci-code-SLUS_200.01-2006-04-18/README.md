# The Da Vinci Code: Apr 18, 2006 prototype

Original names kept in this prototype's program: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | The Da Vinci Code |
| Region | North America (NTSC-U) (from the serial) |
| Serial | SLUS_200.01 |
| Build date | Apr 18, 2006 16:19:09 (as Hidden Palace gives it) |
| Source | [Hidden Palace: The Da Vinci Code (Apr 18, 2006 prototype)](https://hiddenpalace.org/The_Da_Vinci_Code_(Apr_18,_2006_prototype)); disc image from the Internet Archive item [TheDaVinciCodeApr182006prototype](https://archive.org/details/TheDaVinciCodeApr182006prototype), file `The Da Vinci Code (Apr 18, 2006 prototype).7z` |

## Program

`SLUS_200.01` on the disc.

| | |
|---|---|
| SHA-1 | `97975003fbde09bbff3da978ca399a17a26f6cb5` (60,213,348 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2) |
| Named functions | 26,403 |
| Named variables | 12,056 |
| Debug information | DWARF 1: 3,930 types, 23,894 prototypes, 4,716 variables |
| Source files named | 1,110 |

Files: [`symbols.tsv`](symbols.tsv), [`sources.txt`](sources.txt), [`types.txt`](types.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
