# PS2 & PS1 Decomp Library

**Matching C for the libraries every PlayStation 2 and PlayStation 1 game links**: Sony's PS2 SDK (EE kernel, SIF RPC,
libgraph, libdma, libcdvd, libmc, libpad, libvu0, libipu, libmpeg), CRI ADX and Sofdec, libc (newlib), libgcc
soft-float, libm and zlib for PS2, and Sony's PsyQ libraries (libapi, libgpu, libgte, libcd, libspu, libetc) for PS1.

If you are decompiling a PS2 or PS1 game (splat, ee-gcc, mwccps2, PsyQ, decomp.me), your game probably links dozens of
these functions. Take them from here instead of decompiling them again.

**[Search all functions →](https://hab3x.github.io/ps2-decomp-library/)** · [Quick start](#quick-start) ·
[What's inside](#whats-inside) · [Every PS2 and PS1 decomp](data/INDEX.md)

> [!NOTE]
> An unofficial community collection, not affiliated with Sony, CRI Middleware or anyone else. It holds C written to
> rebuild games' code. No game data, binaries, compilers or SDK files are included.

## Quick start

1. **Find your function.** Search by name on the [search page](https://hab3x.github.io/ps2-decomp-library/), or in a
   clone:
   ```sh
   git clone https://github.com/HAB3X/ps2-decomp-library
   grep -rn "sceSifInitRpc" src/
   ```
2. **Check the compiler.** The line above each function says what rebuilds it exactly, for example
   `// cc: ee-gcc2.96 -O2 -G0`. Use the same compiler and flags for that file in your project.
3. **Copy it in and rename.** The C keeps the names it was written with. Map them to your game's (a `#define` or your
   symbol list) and replace placeholder addresses such as `D_002C5A30` or `func_002333B4` with your game's.
4. **Build and compare.** If it matches your game's bytes, it's done. If not, your game may link another version of
   the library: look for the same function in the other versions.

## What's inside

| What | Where | Functions |
|---|---|---|
| PS2 library C proven against retail games (Sony SDK, CRI ADX/Sofdec) | [`src/ps2/`](src/ps2) | 1,251 |
| PS2 library C that rebuilds one retail game exactly, not yet checked against a second (CRI, Sony SDK, libc, zlib, RenderWare), with each compiler version found | `src/ps2/*/one-game/` | 736 in 953 versions |
| PS2 functions proven identical across decomps (Sony SDK, libc, libgcc, libm, zlib), with every version found | [`data/crossmatch/`](data/crossmatch/SUMMARY.md) | 1,352 in 7,593 versions |
| Original open-source libgcc (GCC 2.95), newlib 1.8–1.12 and zlib 1.1.3–1.2.3, the versions PS2 games shipped | [`upstream/`](upstream) | whole libraries |
| PS1 library C (PsyQ, libc, zlib, CRI) from PS1 decomps, not yet cross-matched | [`src/ps1/`](src/ps1) | 4,003 |
| Every library function found in 334 public decomps, with how many have it as C | [`data/catalog/`](data/catalog/SUMMARY.md) | ~44,800 names |
| The list of every public PS2 and PS1 decomp, by game | [`data/INDEX.md`](data/INDEX.md) | 315 decomps |
| Original function and variable names, source file names and debug types kept in prototype and debug builds (no code or game data) | [`data/symbols/`](data/symbols/INDEX.md) | 15 builds of 14 games, 159,364 functions |

Indexes for scripts: [`ps2-functions.csv`](ps2-functions.csv), [`ps2-one-game-functions.csv`](ps2-one-game-functions.csv), [`ps1-functions.csv`](ps1-functions.csv),
[`data/crossmatch/matches.tsv`](data/crossmatch/matches.tsv).

Layout: one folder per console, then per library (`src/ps2/sony/`, `src/ps2/cri/`, `src/ps1/sony_sdk/`...). As
versions are identified, each gets its own folder below its library, so every version variation is kept.

## Compilers

None are included. PS2 libraries were built with Sony's ee-gcc 2.9-991111, 2.9-991111-01 or 2.96 (`-O2 -G0` in most
games); game code mostly with Metrowerks (mwccps2). PS1 libraries used PsyQ's GCC 2.6–2.95 with ASPSX. decomp.me and
the decomp toolchain projects provide builds of these.

## Tools

All in Python 3; run from the repository root.

| Tool | Does |
|---|---|
| `tools/downloader/ps2_decomps.py all` | Finds every public PS2 and PS1 decomp on GitHub, sorts them and clones their source into `decomps/` (not committed) |
| `tools/catalog/library_functions.py` | Lists every library function the downloaded decomps contain |
| `tools/crossmatch/` | Compiles their library C with the PS2 compilers and finds functions identical across games |
| `tools/build/upstream.py` | Compiles the original libgcc, newlib and zlib with Sony's ee-gcc and matches them against a game's splat asm |
| `tools/catalog/collect_ps1.py` | Collects the PS1 library C into `src/ps1/` |
| `tools/symbols/ps2_symbols.py <program> <folder>` | Writes down the names a PS2 program kept: symbols, source file names, and DWARF 1 or stabs debug types |

## Contributing

Matched a library function in your decomp? Open an issue or pull request with the function, the C, and the compiler
and flags that match. Know a PS2 or PS1 decomp missing from [the index](data/INDEX.md)? Say so, or rerun the downloader.

## Licences

The functions were gathered from public decomps under permissive licences or with their authors' permission. The MIT
notices in [`LICENSES/`](LICENSES) must travel with the code they cover. The upstream libraries keep their own
licences (GPL with the libgcc exception, newlib's BSD-style licences, the zlib licence), beside their code.
