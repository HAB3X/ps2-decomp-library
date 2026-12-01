/* lain_press: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: ASPSX
int CdRead2(int mode)
{
    int lba = s_setloc_lba >= 0 ? s_setloc_lba : CdPosToInt(CdLastPos());

    if (mode == 0) {
        LainSt_Stop();
        return 1;
    }
    if (lba < 0)
        return 0;
    LainSt_StartAt(lba, mode);
    return 1;
}

// cc: ASPSX
void DecDCTReset(int mode)
{
    if (!s_ready)
        mdec_init_tables();
    s_in = s_in_end = NULL;
    s_mb_pos = s_mb_bytes = 0;
    s_in_pending = s_out_pending = 0;
    if (mode == 0) { /* full reset: default tables, 15bpp */
        int k;
        for (k = 0; k < 64; k++)
            s_qt_y[k] = s_qt_c[k] = k_default_qt[s_zigzag[k]];
        s_depth = 3;
        s_signed = s_stp = 0;
    }
}

// cc: ASPSX
void DecDCTin(u_int *buf, int mode)
{
    u_int cmd;
    int depth;

    if (!s_ready)
        mdec_init_tables();
    cmd = buf[0];
    depth = (cmd >> 27) & 3;
    /* mode bit 0: 24bpp output (clears depth bit 27), else 15bpp;
     * mode bit 1: set bit 15 (STP) of every 15bpp pixel. */
    if (mode & 1)
        depth &= ~1;
    else
        depth |= 1;
    s_depth = depth;
    s_signed = (cmd >> 26) & 1;
    s_stp = (mode & 2) ? 1 : (int)((cmd >> 25) & 1);
    s_in = (const u_short *)(buf + 1);
    s_in_end = s_in + (cmd & 0xFFFF) * 2;
    s_mb_pos = s_mb_bytes = 0;

    s_in_pending = 1;
    mdec_trampoline();
}

// cc: ASPSX
void DecDCTinCallback(void (*func)(void))
{
    s_in_cb = func;
}

// cc: ASPSX
int DecDCTinSync(int mode)
{
    (void)mode;
    return 0; /* never busy */
}

// cc: ASPSX
void DecDCToutCallback(void (*func)(void))
{
    s_out_cb = func;
}

// cc: ASPSX
int DecDCToutSync(int mode)
{
    (void)mode;
    return 0;
}
