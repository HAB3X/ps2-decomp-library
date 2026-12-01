/* ovl_64: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: gcc 2.8.1
u32 mdec_getStatus(void) {
    return *g_mdec1Reg;
}
