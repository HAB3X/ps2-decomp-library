# Killer7: Feb 22, 2005 prototype

Original names kept in this prototype's programs: every named function and variable with its address and size.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Killer7 |
| Region | Japan (NTSC-J) (from the serial) |
| Serial | SLPS_659.47 |
| Build date | Feb 22, 2005 13:00:27 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Killer7 (Feb 22, 2005 prototype)](https://hiddenpalace.org/Killer7_(Feb_22,_2005_prototype)); disc image from the Internet Archive item [Killer7Feb222005prototype](https://archive.org/details/Killer7Feb222005prototype), file `Killer7 (Feb 22, 2005 prototype).7z` |

## Programs

### `MODULES/CRI/SNDFI.IRX`

| | |
|---|---|
| SHA-1 | `5b4b4765c3990c5cb58fe697133fc92bb025d7a6` (87,728 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2_IOP) |
| Named functions | 85 |
| Named variables | 28 |
| Debug information | none |
| Source files named | 0 |

Files: [`SNDFI.IRX/symbols.tsv`](SNDFI.IRX/symbols.tsv)

### `MODULES/RW/RTFSSIOP.IRX`

| | |
|---|---|
| SHA-1 | `2124d6646cbfc3565f3066d445ec70176e4f334c` (32,048 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2_IOP) |
| Named functions | 68 |
| Named variables | 64 |
| Debug information | none |
| Source files named | 0 |

Files: [`RTFSSIOP.IRX/symbols.tsv`](RTFSSIOP.IRX/symbols.tsv)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
