/* rock_neo_exe: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: maspsx
void Card_init(void)
{
    EnterCriticalSection();
    D_80098708 = OpenEvent(SwCARD, EvSpIOE, EvMdNOINTR, NULL);
    D_8009870C = OpenEvent(SwCARD, EvSpERROR, EvMdNOINTR, NULL);
    D_80098710 = OpenEvent(SwCARD, EvSpTIMOUT, EvMdNOINTR, NULL);
    D_80098714 = OpenEvent(SwCARD, EvSpNEW, EvMdNOINTR, NULL);
    D_80098718 = OpenEvent(HwCARD, EvSpIOE, EvMdNOINTR, NULL);
    D_8009871C = OpenEvent(HwCARD, EvSpERROR, EvMdNOINTR, NULL);
    D_80098720 = OpenEvent(HwCARD, EvSpTIMOUT, EvMdNOINTR, NULL);
    D_80098724 = OpenEvent(HwCARD, EvSpNEW, EvMdNOINTR, NULL);
    ExitCriticalSection();
    EnableEvent(D_80098708);
    EnableEvent(D_8009870C);
    EnableEvent(D_80098710);
    EnableEvent(D_80098714);
    EnableEvent(D_80098718);
    EnableEvent(D_8009871C);
    EnableEvent(D_80098720);
    EnableEvent(D_80098724);
    InitCARD(1);
    StartCARD();
    _bu_init();
}
