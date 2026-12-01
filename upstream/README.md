# Upstream sources

Original open-source code of libraries PS2 games link, at the versions Sony's ee-gcc toolchains shipped or games
embedded. Compiled with the matching ee-gcc, much of it should rebuild those games' functions byte for byte, which is
the safest code this collection can carry. Only the library source and licence files are kept; the original archives'
SHA-256 sums are in `SOURCES.sha256`.

| Folder | What | From | Licence |
|---|---|---|---|
| `gcc-2.95.2/`, `gcc-2.95.3/` | libgcc: integer helpers (`libgcc2.c`, `longlong.h`) and soft-float maths (`config/fp-bit.c`), MIPS config | ftp.gnu.org, gcc-core | GPL with the libgcc runtime exception (in each file's header); `COPYING`, `COPYING.LIB` |
| `newlib-1.8.2/` to `newlib-1.12.0/` | newlib's C library (`libc`) and maths library (`libm`), MIPS machine code only | sourceware.org | BSD-style per file; `COPYING.NEWLIB` lists them |
| `zlib-1.1.3/` to `zlib-1.2.3/` | zlib compression | zlib.net fossils | zlib licence (in `README` and `zlib.h`) |

Sony's ee-gcc 2.9-991111 and 2.96 are both based on GCC 2.95-era sources, and the SDKs shipped newlib 1.x, so these
versions cover the PS2's lifetime. Next step: compile each with the PS2 compilers and match against the decomps'
binaries, keeping every function that rebuilds exactly.
