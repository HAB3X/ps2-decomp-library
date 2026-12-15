# Crash Bandicoot: The Wrath Of Cortex: May 15, 2001 prototype

Original names kept in this prototype's programs: every named function and variable with its address and size, the source files it was built from, and the types and prototypes its debug information describes.
No code, data or game files are included: bring your own copy of the build to use them.

| | |
|---|---|
| Game | Crash Bandicoot: The Wrath Of Cortex |
| Region | unknown (from the serial) |
| Serial | SCEU_000.01 |
| Build date | May 15, 2001 19:03:46 (as Hidden Palace gives it) |
| Source | [Hidden Palace: Crash Bandicoot: The Wrath Of Cortex (May 15, 2001 prototype)](https://hiddenpalace.org/Crash_Bandicoot:_The_Wrath_Of_Cortex_(May_15,_2001_prototype)); disc image from the Internet Archive item [CrashBandicootTheWrathOfCortexMay152001prototype](https://archive.org/details/CrashBandicootTheWrathOfCortexMay152001prototype), file `Crash Bandicoot - The Wrath Of Cortex (May 15, 2001 prototype).7z` |

## Programs

### `SCEU_000.01`

| | |
|---|---|
| SHA-1 | `7804eb2ac780f6eb0ca28d74d71d62039d422b48` (4,587,534 bytes) |
| Compiler | unknown |
| Named functions | 2,846 |
| Named variables | 1,685 |
| Debug information | stabs: 995 entries |
| Source files named | 203 |

Files: [`symbols.tsv`](symbols.tsv), [`sources.txt`](sources.txt), [`types.txt`](types.txt)

### `SYS/STREAM.IRX`

| | |
|---|---|
| SHA-1 | `23df63789203aa0c1a63997483cc9d0ec1ce1c9d` (120,549 bytes) |
| Compiler | unknown |
| Named functions | 63 |
| Named variables | 133 |
| Debug information | stabs: 283 entries |
| Source files named | 3 |

Files: [`STREAM.IRX/symbols.tsv`](STREAM.IRX/symbols.tsv), [`STREAM.IRX/sources.txt`](STREAM.IRX/sources.txt), [`STREAM.IRX/types.txt`](STREAM.IRX/types.txt)

## The files

- `symbols.tsv`: one row per named function or variable, by address: address, size, section (or overlay), kind (`func` or `data`), name.
- `sources.txt`: source file paths as the program records them (symbol table file entries and debug compile units).
- `types.txt`: only where the program has debug information. For DWARF 1 (Metrowerks), structs, unions, enums and typedefs with member offsets, then function prototypes with their address and source file, then global variables. For stabs (ee-gcc), the raw stab strings. Generated from the debug data and not compilable as is.

## How they were extracted

The program was taken from the disc image and read with `python3 -I tools/symbols/ps2_symbols.py <program> <folder>` from this repository. It reads the ELF symbol table, the `.debug` section (DWARF 1), `.stab` and the `.mdebug` symbolic table. Names, addresses and sizes are as the program stores them; nothing was renamed or guessed.

Check your copy against the SHA-1 above before relying on the addresses.
