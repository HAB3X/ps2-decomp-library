# ps2-lib-matches

C for PlayStation 2 library functions that compile to the same bytes in two or more retail games. It is meant for
people decompiling PS2 games: when your game links one of these functions, the C here should rebuild it exactly with
the compiler and flags listed.

**This is an unofficial community collection.** It is not Sony's or CRI Middleware's code or software kit, and it is
not affiliated with or endorsed by either company. It is C written to rebuild games' code. No game data, binaries, compilers or SDK files are included.

## What's here

One folder per console, then per library: `src/ps2/<library>/` and `src/ps1/<library>/`. When cross-matching
identifies which library version a function belongs to, it goes in a version folder below its library
(`src/ps2/sony/<SDK version>/`), so every version variation is kept.

| Folder | What | Functions |
|---|---|---|
| `src/ps2/sony/` | Sony's runtime libraries: kernel, DMA, graphics, controller, disc, IPU, VU0, libc | 339 |
| `src/ps2/cri/` | CRI's ADX audio and Sofdec video libraries, grouped by module prefix (ADXT, ADXF, SFD, MPV...) | 912 |

Every function was matched exactly (10 or more instructions, identical once the fields the linker fills in are hidden)
in at least two games, so it is the library's code rather than one game's. `ps2-functions.csv` lists each one with its
compiler and flags, its size, and the games it matches in. Each function in `src/` starts with a comment line:

```c
// cc: <compiler> <flags>                   what rebuilds it exactly
```

## Using it

The C keeps the names and types it was written with, so it won't build on its own. Copy a function into your project, map
its names to yours, and supply the types from your headers. Some functions refer to variables or other
functions by placeholder names such as `D_002C5A30` or `func_002333B4`: those are addresses in the game it was written for. Replace
them with your game's.

The compilers are not included. The Sony libraries were built with Sony's ee-gcc (2.9-991111, 2.9-991111-01 or 2.96);
CRI's with ee-gcc 2.96 in most games.

## PS1 libraries (separate)

`src/ps1/` starts a sister collection for the PlayStation 1: 2,303 library functions, mostly Sony's PsyQ libraries
(libapi, libgpu, libgte, libcd, libspu, libetc...) plus libc, zlib and CRI, as C taken from PS1 decomps that are CC0
or MIT licensed or whose authors gave permission (`data/permissions.txt`). Each has the compiler its decomp uses
(`ps1-functions.csv`). They are not cross-matched yet. MIT notices are in `LICENSES/ps1/`.

## Finding more: the PS2 decomp downloader

The collection grows by matching library code across every public PS2 decompilation. `tools/downloader/ps2_decomps.py`
finds them on GitHub, decides which are PS2 game decomps, and clones their source:

```sh
python3 -I tools/downloader/ps2_decomps.py all      # search, meta, classify, clone, index
```

It needs the GitHub CLI (`gh`, signed in) and git, and only clones and reads code; it never builds or runs it. The
decomps go into `decomps/` (not committed: other people's code, several GB): PS2 game decomps at the top, PS1 decomps
in `decomps/ps1/` (a different SDK, kept for a PS1 library later) and other-console decomps that carry CRI's
ADX/Sofdec C in `decomps/cri/` (more versions of that middleware). `data/` holds the search hits, every
candidate's details, the keep or drop verdict with its reason (`classified.tsv`, where hand-written verdicts override
the script's), and `INDEX.md`, the list of what was downloaded. Each step only adds to what earlier runs found.

## Licences

The functions were gathered with permission. Two files in `LICENSES/` are MIT licence notices that must travel with
code they cover.
