/* mwplysetlimittime: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2
void MWSFD_SetCond(MWPLY mwply, Sint32 index, Sint32 value);

void mwPlySetLimitTime(MWPLY mwply, Sint32 limit_time) {
    if (!MWSFD_IsEnableHndl()) {
        MWSFSVM_Error("E1122625: mwPlySetLimitTime: handle is invalid.");
        return;
    }
    MWSFD_SetCond(mwply, 0x36, limit_time * 1000);
}
