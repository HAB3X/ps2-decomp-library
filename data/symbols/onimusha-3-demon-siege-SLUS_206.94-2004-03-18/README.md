# Onimusha 3: Demon Siege: Mar 18, 2004 prototype

Original names kept in this prototype's programs: every named function and variable with its address and size, the source files it was built from.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Onimusha 3: Demon Siege |
| Region | North America (NTSC-U) (from the serial) |
| Serial | SLUS_206.94 |
| Build date | Mar 18, 2004 13:23:59 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Onimusha 3: Demon Siege (Mar 18, 2004 prototype)](https://hiddenpalace.org/Onimusha_3:_Demon_Siege_(Mar_18,_2004_prototype)); disc image from the Internet Archive item [Onimusha3DemonSiegeMar182004prototype](https://archive.org/details/Onimusha3DemonSiegeMar182004prototype), file `Onimusha 3 - Demon Siege (Mar 18, 2004 prototype).7z` |

## Programs

### `IMAGE/MODULES/SNDDRV.IRX`

| | |
|---|---|
| SHA-1 | `c4bd9562315332e4e47ea8ca7eac50b07c425646` (41,584 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2_IOP) |
| Named functions | 71 |
| Named variables | 79 |
| Debug information | none |
| Source files named | 0 |

Files: [`SNDDRV.IRX/symbols.tsv`](SNDDRV.IRX/symbols.tsv)

### `IMAGE/MODULES/CRI_ADXI.IRX`

| | |
|---|---|
| SHA-1 | `d7f290acd0f8b59d1a910d27c717a4cf2c672344` (116,325 bytes) |
| Compiler | unknown |
| Named functions | 275 |
| Named variables | 152 |
| Debug information | file names only (.mdebug) |
| Source files named | 23 |

Files: [`CRI_ADXI.IRX/symbols.tsv`](CRI_ADXI.IRX/symbols.tsv), [`CRI_ADXI.IRX/sources.txt`](CRI_ADXI.IRX/sources.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was streamed out of the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
