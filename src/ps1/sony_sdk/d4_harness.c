/* d4_harness: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: unknown
int CdControl(u_char com, u_char *param, u_char *result) {
    (void)param;
    (void)result;
    g_d4_spy.last_cd_cmd = com;
    g_d4_spy.cd_ctrl++;
    return 1;
}

// cc: unknown
CdlLOC *CdIntToPos(int i, CdlLOC *p) {
    if (p) {
        p->minute = (u8)((i / 75) / 60);
        p->second = (u8)((i / 75) % 60);
        p->sector = (u8)(i % 75);
        p->track = 1;
    }
    return p;
}

// cc: unknown
void SsSetSerialVol(char s_num, short voll, short volr) {
    (void)s_num;
    (void)voll;
    (void)volr;
    g_d4_spy.ss_serial++;
}
