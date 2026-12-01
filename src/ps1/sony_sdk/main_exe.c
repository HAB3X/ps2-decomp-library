/* main_exe: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: maspsx
PACKET *GsGetWorkBase(void)
{
    return GsOUT_PACKET_P;
}

// cc: maspsx
void GsMapModelingData(unsigned long *model)
{
    TmdObjectRecord *object;
    int count;
    int i;

    if (*model & TMD_FLAG_MAPPED)
        return;

    *model |= TMD_FLAG_MAPPED;
    ++model;
    i = 0;
    count = *model++;
    if (count > 0)
    {
        do
        {
            object = (TmdObjectRecord *)(model + i * TMD_OBJECT_WORDS);
            object->sdk.vertop =
                (unsigned long *)((unsigned long)object->sdk.vertop +
                                  (unsigned long)model);
            object->sdk.nortop =
                (unsigned long *)((unsigned long)object->sdk.nortop +
                                  (unsigned long)model);
            object->sdk.primtop =
                (unsigned long *)((unsigned long)object->sdk.primtop +
                                  (unsigned long)model);
            ++i;
        } while (i < count);
    }
}

// cc: maspsx
void GsSetFogParam(GsFOGPARAM *fog)
{
    SetDQA(fog->dqa);
    SetDQB(fog->dqb);
    SetFarColor(fog->rfc, fog->gfc, fog->bfc);
}
