/* kernel: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: unknown
void StopPAD2(void)
{
    k_EnterCriticalSection();
    ChangeClearRCnt(3, 1);
    SysDeqIntRP(2, &pad_intrq);
    k_ExitCriticalSection();
}
