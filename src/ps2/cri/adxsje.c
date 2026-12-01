/* adxsje: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void ADXSJE_Destroy(AdxEnc *e)
{
    if (e == 0) {
        return;
    }
    ADXCRS_Lock();
    if (e->pflt[0] != 0) {
        pflt_destroy(e->pflt[0]);
    }
    if (e->pflt[1] != 0) {
        pflt_destroy(e->pflt[1]);
    }
    /* matching construct: hand search — the four status bytes are cleared together, one word store */
    memset(e, 0, 4);
    ADXCRS_Unlock();
}

// cc: ee-gcc2.96 -O2 -G0
void ADXSJE_SetBlkSmpl(AdxEnc *e, int blklen)
{
    e->nsmpl_blk = blklen;
    if (e->pflt[0] != 0) {
        pflt_destroy(e->pflt[0]);
    }
    e->pflt[0] = pflt_create(e->nsmpl_blk);
    if (e->pflt[1] != 0) {
        pflt_destroy(e->pflt[1]);
    }
    e->pflt[1] = pflt_create(e->nsmpl_blk);
}

// cc: ee-gcc2.96 -O2 -G0
void ADXSJE_SetAinfOutputVol(AdxEnc *e, int v)
{
    if (e->ainf_flg != 1) {
        e->ainf_flg = 1;
        e->hdinfo_size += 36;
    }
    e->outvol = v;
}

// cc: ee-gcc2.96 -O2 -G0
void ADXSJE_SetAinfOutputPan(AdxEnc *e, int i, int v)
{
    if (e->ainf_flg != 1) {
        e->ainf_flg = 1;
        e->hdinfo_size += 36;
    }
    e->outpan[i] = v;
}
