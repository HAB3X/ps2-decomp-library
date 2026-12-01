/* lain_xa: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: ASPSX
int CdReset(int mode)
{
    (void)mode;
    LainCD_Reset();
    return 1;
}
