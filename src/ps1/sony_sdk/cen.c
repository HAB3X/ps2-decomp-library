/* cen: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: cc1-psx-26
static u16 PadSimFacingDirectional(void) {
    u16 padSim = 0;

    if (MARIA.facingLeft) {
        padSim = PAD_LEFT;
    } else {
        padSim = PAD_RIGHT;
    }

    return padSim;
}

// cc: cc1-psx-26
static void SetTilemap(void) {
    g_Tilemap.y = 0x100;
    g_Tilemap.height = 0x200;
    g_Tilemap.x = 0x100;
    g_Tilemap.width = 0x200;
}
