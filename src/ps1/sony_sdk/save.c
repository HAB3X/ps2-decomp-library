/* save: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: maspsx
void MemCard_SetDialogActive(int active) {
    if (active == 0) {
        g_MemCardDialogState = 0;
        MemCard_CloseAll();
        g_GameState.flags &= 0xFFFF3FFF;
    } else if (g_MemCardDialogState == 0) {
        g_MemCardDialogState = 1;
        g_GameState.flags |= 0xC000;
    }
}
