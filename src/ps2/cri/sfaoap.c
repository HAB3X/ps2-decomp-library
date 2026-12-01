/* sfaoap: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
int SFAOAP_ExecServer(void *h)
{
    if (GetArrayElemA0C_35A1C8(h, 6) == 0) return 0;
    return sfaoap_OutputServer(h);
}

// cc: ee-gcc2.96 -O2 -G0
int sfaoap_OutputServer(void *h)
{
    func_0034B7A8(h);
    func_0034B818(h);
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int SFAOAP_Standby(SfdPly *h) {
    if (SFSET_GetCond(h, 6) != 0) {
        SFTRN_CallTrtTrif(h, 3, 5, 0, 0);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void SFAOAP_Start(void *h)
{
    if (GetArrayElemA0C_35A1C8(h, 6) != 0) {
        SFTRN_CallTrtTrif(h, 3, 6, 0, 0);
        do { } while (0);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void SFAOAP_Stop(void *h)
{
    if (GetArrayElemA0C_35A1C8(h, 6) != 0) {
        SFTRN_CallTrtTrif(h, 3, 7, 0, 0);
        do { } while (0);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void SFAOAP_Pause(void *h, int flag)
{
    if (GetArrayElemA0C_35A1C8(h, 6) != 0) {
        SFTRN_CallTrtTrif(h, 3, 8, flag, 0);
        do { } while (0);
    }
}
