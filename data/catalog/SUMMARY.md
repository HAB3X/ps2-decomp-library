# Library functions in the downloaded decomps

Found by `tools/catalog/library_functions.py` in every decomp under `decomps/`: each library function the decomps define as C, as draft C (`NON_MATCHING`) or still as assembly. A name can appear in many decomps; the widely shared ones are the best candidates for matching across games. Recognised by name and folder, so a few game functions with library-like names may slip in.

## PS2 decomps

| Library | Distinct functions | With C in 1 decomp | With C in 2+ decomps | Only asm or draft | Decomps |
|---|---|---|---|---|---|
| CRI | 15,749 | 12,046 | 1,938 | 1,765 | 44 |
| RenderWare | 5,845 | 4,748 | 65 | 1,032 | 14 |
| Sony SDK | 6,836 | 4,341 | 1,416 | 1,079 | 102 |
| libc | 2,093 | 1,487 | 253 | 353 | 108 |
| libgcc | 557 | 353 | 190 | 14 | 64 |
| libm | 85 | 15 | 70 | 0 | 60 |
| zlib | 262 | 220 | 42 | 0 | 34 |

## PS1 decomps

| Library | Distinct functions | With C in 1 decomp | With C in 2+ decomps | Only asm or draft | Decomps |
|---|---|---|---|---|---|
| CRI | 40 | 40 | 0 | 0 | 4 |
| RenderWare | 4 | 4 | 0 | 0 | 1 |
| Sony SDK | 5,346 | 2,681 | 1,042 | 1,623 | 58 |
| libc | 197 | 120 | 44 | 33 | 35 |
| libgcc | 55 | 17 | 4 | 34 | 11 |
| libm | 2 | 2 | 0 | 0 | 3 |
| zlib | 50 | 43 | 7 | 0 | 7 |

## Other consoles (CRI)

| Library | Distinct functions | With C in 1 decomp | With C in 2+ decomps | Only asm or draft | Decomps |
|---|---|---|---|---|---|
| CRI | 5,394 | 3,314 | 2,068 | 12 | 19 |
| RenderWare | 1,659 | 1,659 | 0 | 0 | 3 |
| Sony SDK | 277 | 213 | 64 | 0 | 4 |
| libc | 254 | 109 | 145 | 0 | 16 |
| libgcc | 6 | 6 | 0 | 0 | 1 |
| libm | 48 | 11 | 37 | 0 | 14 |
| zlib | 17 | 7 | 10 | 0 | 5 |

## Most widely shared PS2 library functions with C

| Library | Function | Decomps with C |
|---|---|---|
| Sony SDK | `sceSifBindRpc` | 46 |
| Sony SDK | `sceGsResetGraph` | 43 |
| Sony SDK | `sceSifInitRpc` | 43 |
| Sony SDK | `sceSifSyncIop` | 41 |
| Sony SDK | `sceMcMkdir` | 40 |
| Sony SDK | `sceSifCallRpc` | 40 |
| Sony SDK | `sceMcOpen` | 39 |
| libc | `write` | 38 |
| Sony SDK | `sceGsSyncV` | 38 |
| Sony SDK | `sceFsReset` | 38 |
| Sony SDK | `sceMcClose` | 38 |
| Sony SDK | `sceSifRebootIop` | 38 |
| Sony SDK | `sceClose` | 38 |
| Sony SDK | `sceSifCheckStatRpc` | 37 |
| Sony SDK | `sceCdSync` | 37 |
| Sony SDK | `sceGsGetGParam` | 37 |
| Sony SDK | `sceMcGetDir` | 37 |
| Sony SDK | `sceDmaGetChan` | 37 |
| Sony SDK | `sceMcRead` | 37 |
| libc | `close` | 37 |
| Sony SDK | `sceGsSyncPath` | 37 |
| Sony SDK | `sceCdMmode` | 37 |
| Sony SDK | `sceMcSync` | 36 |
| libc | `read` | 36 |
| Sony SDK | `sceMcGetInfo` | 36 |
| Sony SDK | `sceMcFormat` | 36 |
| Sony SDK | `sceMcInit` | 36 |
| Sony SDK | `sceCdInit` | 36 |
| Sony SDK | `sceOpen` | 36 |
| Sony SDK | `sceSifInitIopHeap` | 35 |
| Sony SDK | `sceSifLoadModule` | 35 |
| Sony SDK | `sceMcWrite` | 35 |
| libc | `atoi` | 34 |
| libc | `printf` | 34 |
| Sony SDK | `sceMcDelete` | 34 |
| libc | `free` | 34 |
| Sony SDK | `sceCdRead` | 34 |
| Sony SDK | `sceSifSendCmd` | 33 |
| Sony SDK | `sceSifSetRpcQueue` | 33 |
| Sony SDK | `sceDmaReset` | 33 |
| Sony SDK | `sceCdDiskReady` | 33 |
| Sony SDK | `scePadSetMainMode` | 33 |
| Sony SDK | `scePadSetActAlign` | 33 |
| Sony SDK | `sceRead` | 33 |
| libc | `sprintf` | 33 |
| Sony SDK | `sceSifExitCmd` | 32 |
| Sony SDK | `sceDmaSend` | 32 |
| libm | `isnan` | 32 |
| Sony SDK | `scePadSetActDirect` | 32 |
| Sony SDK | `scePadEnterPressMode` | 32 |
| Sony SDK | `sceSifAllocIopHeap` | 31 |
| libc | `rand` | 31 |
| libm | `isinf` | 31 |
| Sony SDK | `isceSifSendCmd` | 31 |
| Sony SDK | `scePrintf` | 31 |
| libc | `open` | 31 |
| Sony SDK | `sceGsPutDispEnv` | 31 |
| Sony SDK | `scePadGetState` | 31 |
| Sony SDK | `scePadRead` | 31 |
| Sony SDK | `scePadInfoPressMode` | 31 |
