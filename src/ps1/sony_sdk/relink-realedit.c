/* relink-realedit: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: maspsx
static inline void PadProcShock(s32 port, s32 value1, s32 value2)
{
    PadProcPort *p = (PadProcPort *)&PadPort[port >> 4][port & 3];
    PadProcPort *q = p;

    if (D_8001005D != 0)
    {
        if (value2 < 0)
        {
            p->act1 = value1;
            p->act2 = value2 + 0x100;
        }
        else
        {
            p->act1 = value1;
            p->act2 = value2;
        }
    }
    else
    {
        q->act1 = 0;
        q->act2 = 0;
    }
}
