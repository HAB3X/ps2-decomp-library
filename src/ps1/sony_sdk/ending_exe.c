/* ending_exe: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: maspsx
void PadProc(void)
{
    int ct;

    ComPad(PAD_PORT_1, ComBuf[0]);
    ComPad(PAD_PORT_2, ComBuf[1]);

    ct = -PadArrange.time++;
    ct += PadArrange.attack;
    if (ct > 0)
    {
        PadShockApply(PAD_PORT_1, 1,
                      PadArrange.pow * (PadArrange.attack - ct) /
                          PadArrange.attack);
        PadArrange.time++;
        return;
    }

    ct += PadArrange.release;
    if (ct > 0)
    {
        PadShockApply(PAD_PORT_1, 0,
                      PadArrange.pow * ct / PadArrange.release);
        PadArrange.time++;
        return;
    }

    PadShockApply(PAD_PORT_1, 0, 0);
}

// cc: maspsx
void PadShock(s32 port, s32 p1, s32 p2)
{
    PadShockApply(port, p1, p2);
}

// cc: maspsx
void PadShockAR(int port, int pow, int attack, int release)
{
    PadArrange.time = 0;
    PadArrange.pow = pow;
    PadArrange.attack = attack;
    PadArrange.release = release;
}

// cc: maspsx
static inline void PadShockApply(s32 port, s32 act1, s32 act2)
{
    EndingPadPort *p = &EndingPads[port >> PAD_PORT_INDEX_SHIFT]
                         [port & PAD_SLOT_INDEX_MASK];
    EndingPadPort *q = p;

    if (Anakon != 0)
    {
        if (act2 < 0)
        {
            p->act1 = act1;
            p->act2 = act2 + 0x100;
        }
        else
        {
            p->act1 = act1;
            p->act2 = act2;
        }
    }
    else
    {
        q->act1 = 0;
        q->act2 = 0;
    }
}
