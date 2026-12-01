# Roadmap

## Grow it from every PS2 decomp we can find

Goal: a public, ready-made collection of the PS2's standard libraries for future decomps, so a new project can take
these functions instead of decompiling them again.

1. Search for every public PS2 decompilation and download each one, with its licence noted. Done for GitHub with
   `tools/downloader/ps2_decomps.py` (list in `data/INDEX.md`); GitLab and Codeberg had none. Rerun it from time to
   time to pick up new projects.
   `data/catalog/` lists every library function the downloaded decomps contain (`tools/catalog/library_functions.py`):
   about 6,800 distinct Sony kit functions, 15,700 CRI, 5,800 RenderWare, 2,100 libc, 560 libgcc and 260 zlib in the PS2
   decomps, with how many decomps have each as C. Start with the widely shared ones.
2. Compile each project's library C (Sony's runtime libraries, CRI ADX/Sofdec, libc, libgcc, network and HTTPS
   libraries) with the Sony compilers it was built with, and compare the results across games.
   Libraries to collect, by how many downloaded decomps have C for them (December 2026):

   | Library | Decomps | C files |
   |---|---|---|
   | libc, newlib and the Metrowerks runtime (MSL) | 48 | 1,719 |
   | libgcc and soft-float maths | 32 | 341 |
   | Sony kernel and SIF (threads, IOP calls) | 30 | 749 |
   | Sony disc, memory card and controller (libcdvd, libmc, libmc2, libpad, libmtap) | 29 | 457 |
   | Sony graphics (libgraph, libgp, libgs, libdma, libvu0, libvif) | 27 | 264 |
   | CRI ADX and Sofdec (more versions than `src/ps2/cri/` has now) | 22 | 3,291 |
   | Sony video (libipu, libmpeg) | 21 | 359 |
   | zlib | 16 | 150 |
   | Sony sound (libsd, libsdr, libsnd, libspu2) | 13 | 23 |
   | RenderWare | 12 | 517 |
   | Sony network (libinsck, netcnf, inet) | 8 | 91 |

3. Keep every function that matches exactly in two or more games, with the compilers and flags that rebuild it.
   Prefer copies under the most permissive licence; ask authors where a licence is missing.
4. Group the functions by library and library version (Sony SDK releases differ), and keep every version variation
   rather than merging them, so a project can find the exact version its game links.
5. Make it build on its own: shared headers for the types the functions use, and a script that compiles each one
   and checks it against a reference.
6. When it's ready, make the repository public.
