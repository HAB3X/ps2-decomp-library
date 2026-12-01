/* runtime: PS1 CRI functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: psyq.
static void sfx_load(void) {
    unsigned n = 0, m = 0;
    char path[64] = "";
    u8 *cnf = pa_read("SYSTEM.CNF", &n), *exe = NULL;
    if (cnf) {
        char t[256];
        const unsigned k0 = n < sizeof t - 1 ? n : (unsigned)sizeof t - 1;
        memcpy(t, cnf, k0);
        t[k0] = 0;
        const char *b = strstr(t, "cdrom:");
        if (b) {
            b += 6;
            while (*b == '\\' || *b == '/') b++;
            int k = 0;
            while (b[k] && b[k] != ';' && b[k] != '\r' && b[k] != '\n' && k < 60) {
                path[k] = b[k] == '\\' ? '/' : b[k];
                k++;
            }
            path[k] = 0;
        }
        free(cnf);
    }
    if (path[0]) exe = pa_read(path, &m);
    int seen = 0;
    for (unsigned o = 0; exe && o + 0x20 < m; o += 4) {
        if (memcmp(exe + o, "pBAV", 4) || ++seen != 2) continue;
        const unsigned ps = exe[o + 0x12] | exe[o + 0x13] << 8,
                       fsize = rd32le(exe + o + 0xC),
                       hs = 0x20 + 0x800 + ps * 0x200 + 0x200;
        if (ps > 128 || fsize <= hs || fsize - hs > o || o + hs > m) break;
        SpuSetTransferStartAddr(0x10000);   /* (past the music's bank) */
        SpuRead(exe + o - (fsize - hs), fsize - hs);
        sfx_vab = SsVabFakeHead(exe + o, -1, 0x10000);
        break;
    }
    free(exe);
    if (sfx_vab >= 0) SsSetReservedVoice(23);
    else port_printf("[launcher] the language menu's sounds are not readable (%s)\n", path[0] ? path : "no SYSTEM.CNF");
}
