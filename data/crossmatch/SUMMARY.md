# Library functions that compile to identical code in two or more decomps

Made by `tools/crossmatch/crossmatch.py`. Each decomp's library C was compiled with the compiler its build files name (or, where they name none we have, with each common Sony ee-gcc in turn) at -O2 -G0, and every function was compared with the linker-filled fields hidden. A function is *proven* when two or more decomps compile it to the same code with the same compiler. A *version* is one distinct compiled form; different versions usually mean a different SDK release, a different compiler or a decomp that doesn't match yet. Versions are counted per compiler, so one C source built by two compilers counts twice.

Caveat: decomps sometimes copy library C from each other, so agreement shows the same C, not always two independent matches. Where a decomp's compiler is a guess (see `decomp-results.tsv`), its builds were not checked against the game.

| Library | Functions compiled | Proven in 2+ decomps | Of those, 10+ instructions | Versions | Functions with 2+ versions |
|---|---|---|---|---|---|
| Sony SDK | 3,516 | 1,060 | 796 | 5,549 | 700 |
| libc | 919 | 142 | 111 | 1,236 | 129 |
| libgcc | 345 | 82 | 78 | 516 | 71 |
| libm | 73 | 62 | 51 | 209 | 54 |
| zlib | 76 | 6 | 0 | 83 | 6 |

## Most widely agreed functions

| Library | Function | Decomps agreeing | Versions | Instructions | Compiler |
|---|---|---|---|---|---|
| Sony SDK | `isceSifSendCmd` | 19 | 4 | 15 | ee-gcc2.96 -O2 -G0 |
| Sony SDK | `sceSifSendCmd` | 19 | 4 | 15 | ee-gcc2.96 -O2 -G0 |
| libc | `atoi` | 18 | 4 | 10 | ee-gcc2.96 -O2 -G0 |
| Sony SDK | `sceGsGetGParam` | 18 | 4 | 3 | ee-gcc2.96 -O2 -G0 |
| Sony SDK | `sceSifGetSreg` | 18 | 4 | 5 | ee-gcc2.96 -O2 -G0 |
| Sony SDK | `sceFsReset` | 17 | 7 | 13 | ee-gcc2.96 -O2 -G0 |
| Sony SDK | `sceSifExitCmd` | 17 | 5 | 13 | ee-gcc2.96 -O2 -G0 |
| Sony SDK | `sceGsPutDispEnv` | 16 | 4 | 49 | ee-gcc2.96 -O2 -G0 |
| Sony SDK | `sceMcMkdir` | 16 | 5 | 11 | ee-gcc2.96 -O2 -G0 |
| Sony SDK | `sceSifSetSreg` | 16 | 4 | 6 | ee-gcc2.96 -O2 -G0 |
| libc | `_fstat_r` | 15 | 4 | 23 | ee-gcc2.96 -O2 -G0 |
| libc | `_lseek_r` | 15 | 4 | 24 | ee-gcc2.96 -O2 -G0 |
| libc | `_mbtowc_r` | 15 | 5 | 13 | ee-gcc2.96 -O2 -G0 |
| Sony SDK | `sceDeci2ExRecv` | 15 | 4 | 12 | ee-gcc2.96 -O2 -G0 |
| Sony SDK | `sceDeci2ExSend` | 15 | 4 | 12 | ee-gcc2.96 -O2 -G0 |
| Sony SDK | `sceDeci2Open` | 15 | 4 | 17 | ee-gcc2.96 -O2 -G0 |
| Sony SDK | `sceDeci2Poll` | 15 | 4 | 9 | ee-gcc2.96 -O2 -G0 |
| Sony SDK | `sceDeci2ReqSend` | 15 | 5 | 12 | ee-gcc2.96 -O2 -G0 |
| Sony SDK | `sceDmaGetEnv` | 15 | 3 | 14 | ee-gcc2.96 -O2 -G0 |
| Sony SDK | `sceDmaReset` | 15 | 3 | 58 | ee-gcc2.96 -O2 -G0 |
| Sony SDK | `sceSifExitRpc` | 15 | 4 | 9 | ee-gcc2.96 -O2 -G0 |
| Sony SDK | `sceSifGetNextRequest` | 15 | 5 | 23 | ee-gcc2.96 -O2 -G0 |
| Sony SDK | `sceSifLoadModule` | 15 | 6 | 8 | ee-gcc2.96 -O2 -G0 |
| Sony SDK | `sceSifRemoveRpcQueue` | 15 | 5 | 36 | ee-gcc2.96 -O2 -G0 |
| Sony SDK | `sceSifRpcLoop` | 15 | 4 | 15 | ee-gcc2.96 -O2 -G0 |
| Sony SDK | `sceSifSetCmdBuffer` | 15 | 4 | 6 | ee-gcc2.96 -O2 -G0 |
| libm | `__kernel_cosf` | 14 | 3 | 84 | ee-gcc2.96 -O2 -G0 |
| libm | `__kernel_sinf` | 14 | 4 | 65 | ee-gcc2.96 -O2 -G0 |
| libgcc | `__make_dp` | 14 | 4 | 11 | ee-gcc2.96 -O2 -G0 |
| Sony SDK | `_sceRpcGetFPacket` | 14 | 4 | 12 | ee-gcc2.96 -O2 -G0 |
| libm | `copysignf` | 14 | 4 | 15 | ee-gcc2.96 -O2 -G0 |
| libgcc | `dpcmp` | 14 | 4 | 19 | ee-gcc2.96 -O2 -G0 |
| libgcc | `dpsub` | 14 | 4 | 25 | ee-gcc2.96 -O2 -G0 |
| libgcc | `dptoli` | 14 | 4 | 39 | ee-gcc2.96 -O2 -G0 |
| Sony SDK | `sceDeci2Close` | 14 | 4 | 9 | ee-gcc2.96 -O2 -G0 |
| Sony SDK | `sceDeci2ExLock` | 14 | 4 | 9 | ee-gcc2.96 -O2 -G0 |
| Sony SDK | `sceDeci2ExUnLock` | 14 | 4 | 9 | ee-gcc2.96 -O2 -G0 |
| Sony SDK | `sceDmaPutEnv` | 14 | 3 | 107 | ee-gcc2.96 -O2 -G0 |
| Sony SDK | `sceIpuSync` | 14 | 3 | 25 | ee-gcc2.96 -O2 -G0 |
| Sony SDK | `scePadSetButtonInfo` | 14 | 4 | 44 | ee-gcc2.96 -O2 -G0 |

## Functions with the most versions

Each version is a distinct compiled form; the numbers in brackets are how many decomps have each.

- Sony SDK `sceCdMmode`: 12 versions (5, 3, 3, 2, 2, 1, 1, 1, 1, 1, 1, 1)
- Sony SDK `sceSifCallRpc`: 12 versions (7, 3, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1)
- Sony SDK `sceCdInit`: 11 versions (6, 3, 2, 1, 1, 1, 1, 1, 1, 1, 1)
- Sony SDK `sceFsInit`: 11 versions (5, 4, 2, 2, 1, 1, 1, 1, 1, 1, 1)
- Sony SDK `sceGsSyncPath`: 11 versions (8, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1)
- Sony SDK `sceMcGetInfo`: 11 versions (8, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1)
- Sony SDK `sceMcInit`: 11 versions (8, 4, 1, 1, 1, 1, 1, 1, 1, 1, 1)
- Sony SDK `sceMcWrite`: 11 versions (7, 3, 2, 2, 1, 1, 1, 1, 1, 1, 1)
- Sony SDK `sceCdDiskReady`: 10 versions (8, 3, 3, 1, 1, 1, 1, 1, 1, 1)
- Sony SDK `sceGsSetDefDispEnv`: 10 versions (5, 2, 1, 1, 1, 1, 1, 1, 1, 1)
- Sony SDK `sceMcClose`: 10 versions (10, 2, 2, 2, 1, 1, 1, 1, 1, 1)
- Sony SDK `sceMcDelete`: 10 versions (9, 2, 2, 2, 1, 1, 1, 1, 1, 1)
- Sony SDK `sceMcFormat`: 10 versions (9, 2, 2, 1, 1, 1, 1, 1, 1, 1)
- Sony SDK `sceMcGetDir`: 10 versions (9, 2, 2, 2, 1, 1, 1, 1, 1, 1)
- Sony SDK `sceMcOpen`: 10 versions (9, 3, 2, 2, 1, 1, 1, 1, 1, 1)
- Sony SDK `sceMcRead`: 10 versions (7, 4, 2, 2, 1, 1, 1, 1, 1, 1)
- Sony SDK `sceOpen`: 10 versions (5, 4, 4, 3, 1, 1, 1, 1, 1, 1)
- Sony SDK `sceSifBindRpc`: 10 versions (11, 3, 3, 2, 2, 1, 1, 1, 1, 1)
- Sony SDK `_sceSifSendCmd`: 9 versions (11, 3, 2, 1, 1, 1, 1, 1, 1)
- Sony SDK `cdvd_exit`: 9 versions (3, 2, 2, 1, 1, 1, 1, 1, 1)
- Sony SDK `sceCdSync`: 9 versions (10, 3, 3, 2, 1, 1, 1, 1, 1)
- Sony SDK `sceClose`: 9 versions (10, 4, 3, 1, 1, 1, 1, 1, 1)
- Sony SDK `sceGsExecStoreImage`: 9 versions (4, 2, 1, 1, 1, 1, 1, 1, 1)
- Sony SDK `sceIoctl`: 9 versions (7, 3, 2, 2, 1, 1, 1, 1, 1)
- Sony SDK `sceMpegCreate`: 9 versions (3, 2, 2, 2, 1, 1, 1, 1, 1)

## Decomps

111 decomps have library C. Compiler: 37 name one we have, 25 name several (each tried), 1 name one per file, 48 name none we have (the common ones were tried). 74 produced at least one signed library function. Per-decomp counts and the first compile error are in `decomp-results.tsv`; compilers and include folders in `build-configs.tsv`.
