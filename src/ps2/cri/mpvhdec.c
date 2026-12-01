/* mpvhdec: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
int mpvhdec_GetCurDelim(SjObj *sj)
{
    SjChunk ck;

    sj->vt->getChunk(sj, 1, 0x7FFFFFFF, &ck);
    sj->vt->ungetChunk(sj, 1, &ck);
    if (ck.len < 4) return 0;
    return MPV_CheckDelim(ck.data);
}
