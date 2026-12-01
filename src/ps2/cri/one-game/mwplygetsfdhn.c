/* mwplygetsfdhn: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2 -G0 -g3
SFPLY mwPlyGetSfdHn(MWPLY mwply) {
    if (!MWSFD_IsEnableHndl(mwply)) {
        MWSFSVM_Error("E1122640: mwPlyGetSfdHn: handle is invalid.");
        return NULL;      
    }
    return mwply->sfply;
}
