# Crash Bandicoot: The Wrath Of Cortex: Sep 21, 2001 prototype

Original names kept in this prototype's program: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Crash Bandicoot: The Wrath Of Cortex |
| Region | North America (NTSC-U) (from the serial) |
| Serial | SLUS_202.38 |
| Build date | Sep 21, 2001 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Crash Bandicoot: The Wrath Of Cortex (Sep 21, 2001 prototype)](https://hiddenpalace.org/Crash_Bandicoot:_The_Wrath_Of_Cortex_(Sep_21,_2001_prototype)); disc image from the Internet Archive item [CrashBandicootTheWrathOfCortex20010921](https://archive.org/details/CrashBandicootTheWrathOfCortex20010921), file `Crash_Bandicoot-The_Wrath_of_Cortex-2001-09-21.7z` |

## Program

`SLUS_202.38` on the disc.

| | |
|---|---|
| SHA-1 | `3e1af40a6ecd9b49688099df302d141b779cb99e` (6,823,304 bytes) |
| Compiler | unknown |
| Named functions | 3,748 |
| Named variables | 3,349 |
| Debug information | stabs: 995 entries |
| Source files named | 227 |

Files: [`symbols.tsv`](symbols.tsv), [`sources.txt`](sources.txt), [`types.txt`](types.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
