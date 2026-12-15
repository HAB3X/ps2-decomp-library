# ESPN International Track & Field: Sep 22, 2000 prototype

Original names kept in this prototype's programs: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | ESPN International Track & Field |
| Region | Europe (PAL) (from the serial) |
| Serial | SLES_500.36 |
| Build date | Sep 22, 2000 19:09:44 (as Hidden Palace gives it) |
| Source | [Hidden Palace: ESPN International Track & Field (Sep 22, 2000 prototype)](https://hiddenpalace.org/ESPN_International_Track_&_Field_(Sep_22,_2000_prototype)); disc image from the Internet Archive item [ESPNInternationalTrackFieldEuropeBeta](https://archive.org/details/ESPNInternationalTrackFieldEuropeBeta), file `ESPN International Track & Field (Europe) (Beta).7z` |

## Programs

### `SLES_500.36`

| | |
|---|---|
| SHA-1 | `f107098ba0131d995ac5424e223933c5333c9b8c` (22,080,628 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.3.1.01) PlayStation2) |
| Named functions | 5,924 |
| Named variables | 8,955 |
| Debug information | DWARF 1: 750 types, 4,927 prototypes, 5,157 variables |
| Source files named | 422 |

Files: [`symbols.tsv`](symbols.tsv), [`sources.txt`](sources.txt), [`types.txt`](types.txt)

### `SOUND/MAIN.IRX`

| | |
|---|---|
| SHA-1 | `333e68e6d7cdcbd689920ff52dd9cc5d7a014fa7` (305,213 bytes) |
| Compiler | unknown |
| Named functions | 336 |
| Named variables | 1,386 |
| Debug information | file names only (.mdebug) |
| Source files named | 16 |

Files: [`MAIN.IRX/symbols.tsv`](MAIN.IRX/symbols.tsv), [`MAIN.IRX/sources.txt`](MAIN.IRX/sources.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
