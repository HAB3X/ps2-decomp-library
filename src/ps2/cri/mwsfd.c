/* mwsfd: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void MWSFD_SetUsePicUsr(int enable)
{
    MWSFLIB_GetLibWorkPtr()->picUsrEnable = enable;
}

// cc: ee-gcc2.96 -O2 -G0
void MWSFD_SetFlowLimit(MwsfdPly *ply, int limit, int cap) {
    MWSTM_SetFlowLimit(ply->stm, limit, cap);
    MWSFLSC_SetFlowLimit(ply, limit);
}
