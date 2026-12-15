# Forgotten Realms: Demon Stone: Jun 4, 2004 prototype

Original names kept in this prototype's programs: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Forgotten Realms: Demon Stone |
| Region | North America (NTSC-U) (from the serial) |
| Serial | SLUS_208.04 |
| Build date | Jun 4, 2004 08:59:43 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Forgotten Realms: Demon Stone (Jun 4, 2004 prototype)](https://hiddenpalace.org/Forgotten_Realms:_Demon_Stone_(Jun_4,_2004_prototype)); disc image from the Internet Archive item [DemonStoneJun42004prototype](https://archive.org/details/DemonStoneJun42004prototype), file `Demon Stone (Jun 4, 2004 prototype).7z` |

## Programs

### `SLUS_208.04`

| | |
|---|---|
| SHA-1 | `83586580a845b79a2b38f2b83a9a2eb6806f858a` (15,004,628 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2) |
| Named functions | 7,486 |
| Named variables | 6,971 |
| Debug information | DWARF 1: 1,597 types, 6,462 prototypes, 1,829 variables |
| Source files named | 627 |

Files: [`symbols.tsv`](symbols.tsv), [`sources.txt`](sources.txt), [`types.txt`](types.txt)

### `IOP/AUDIO.IRX`

| | |
|---|---|
| SHA-1 | `685f082ddac18474aff06949a4bbf312ab92c0b9` (70,416 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2_IOP) |
| Named functions | 160 |
| Named variables | 114 |
| Debug information | none |
| Source files named | 0 |

Files: [`AUDIO.IRX/symbols.tsv`](AUDIO.IRX/symbols.tsv)

### `IOP/FILE.IRX`

| | |
|---|---|
| SHA-1 | `d41263fd2b4f6e331b7548e4975838fe23daaa77` (95,552 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2_IOP) |
| Named functions | 67 |
| Named variables | 74 |
| Debug information | DWARF 1: 32 types, 67 prototypes, 9 variables |
| Source files named | 6 |

Files: [`FILE.IRX/symbols.tsv`](FILE.IRX/symbols.tsv), [`FILE.IRX/sources.txt`](FILE.IRX/sources.txt), [`FILE.IRX/types.txt`](FILE.IRX/types.txt)

### `IOP/FILECD.IRX`

| | |
|---|---|
| SHA-1 | `7fa5f58699c0408f1084c66b562d621ec97c1bbf` (49,728 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2_IOP) |
| Named functions | 76 |
| Named variables | 97 |
| Debug information | none |
| Source files named | 0 |

Files: [`FILECD.IRX/symbols.tsv`](FILECD.IRX/symbols.tsv)

### `IOP/FIREWIRE.IRX`

| | |
|---|---|
| SHA-1 | `dd52eeb3d1d4002767f289bb01e1acefc84c8fd0` (19,232 bytes) |
| Compiler | Metrowerks CodeWarrior (MW MIPS C Compiler (2.4.1.01) PlayStation2_IOP) |
| Named functions | 10 |
| Named variables | 19 |
| Debug information | DWARF 1: 13 types, 10 prototypes, 8 variables |
| Source files named | 5 |

Files: [`FIREWIRE.IRX/symbols.tsv`](FIREWIRE.IRX/symbols.tsv), [`FIREWIRE.IRX/sources.txt`](FIREWIRE.IRX/sources.txt), [`FIREWIRE.IRX/types.txt`](FIREWIRE.IRX/types.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
