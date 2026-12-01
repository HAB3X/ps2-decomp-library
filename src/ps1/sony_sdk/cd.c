/* cd: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: aspsx
int CdGetHeader(u_char* p) {
    u_char result[8];
    int ret;

    ret = CdControl(0x10, NULL, result);
    p[0] = result[0];
    p[1] = result[1];
    p[2] = result[2];
    return ret;
}

// cc: aspsx
int CdGetPos(CdlLOC* p) {
    u_char result[8];
    int ret;

    ret = CdControl(0x11, NULL, result);
    p->minute = result[5];
    p->second = result[6];
    p->sector = result[7];
    p->track = result[0];
    return ret;
}

// cc: aspsx
int CdGetStatus(u_char* status) {
    u_char result[8];
    int ret;

    ret = CdControlB(CdlNop, NULL, result);
    *status = result[0];
    return ret;
}

// cc: aspsx
void CdInitFileSystem(void) {
    _96_vec();
    VSync(0);
    CdReset();
    VSync(0);
    CdSyncCallback(def_cbsync);
    VSync(0);
    CdReadyCallback(def_cbready);
    VSync(0);
    CdReadCallback(def_cbread);
}

// cc: aspsx
int CdSetFilter(u_char file, u_char chan) {
    u_char param[4];

    param[0] = file;
    param[1] = chan;
    return CdControlB(0x0D, param, NULL);
}

// cc: aspsx
int CdSetMode(u_char mode) {
    u_char param[4];

    param[0] = mode;
    return CdControl(CdlSetmode, param, NULL);
}
