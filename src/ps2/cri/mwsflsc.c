/* mwsflsc: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void MWSFLSC_SetFlowLimit(MwsfdPly *ply, int min)
{
    LscObj *lsc = ply->lsc;

    if (lsc != 0) {
        LSC_SetFlowLimit(lsc, min);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void MWSFLSC_GetFlowLimit(MwsfdPly *ply, int *min)
{
    *min = LSC_GetFlowLimit(ply->lsc);
}
