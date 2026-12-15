# Monster Hunter: retail v1.02

Original names kept in this release's program: every named function and variable with its address and size.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Monster Hunter |
| Region | Japan (NTSC-J) (from the serial) |
| Serial | SLPM_654.95 |
| Build date | not recorded in the program (its CRI libraries say Sep 18, 2003) |
| Source | Retail Japanese release, version 1.02 (not a Hidden Palace build). Its overlays (game.bin, lobby.bin and others, packed in AFS_DATA.AFS) are code only; their names are in this program's symbol table, under the overlay's name in the section column |

## Program

`SLPM_654.95` on the disc.

| | |
|---|---|
| SHA-1 | `0e6b14fe1f1665313ee3dac87304fcd02816ce44` (5,648,908 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2) |
| Named functions | 15,510 |
| Named variables | 21,180 |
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
