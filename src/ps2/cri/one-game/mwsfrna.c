/* mwsfrna: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2
Sint32 MWSFRNA_GetOutPan(MWPLY mwply, Sint32 chno) {
    return SFD_GetOutPan(mwply->sfply, chno);
}

// cc: ee-gcc2.96 -O2
Sint32 MWSFRNA_GetOutVol(MWPLY mwply) {
    SFD_GetOutVol(mwply->sfply);
}

// cc: ee-gcc2.96 -O2
void MWSFRNA_SetOutPan(MWPLY mwply, Sint32 chno, Sint32 pan) {
    SFD_SetOutPan(mwply->sfply, chno, pan);
}

// cc: ee-gcc2.96 -O2
void MWSFRNA_SetOutVol(MWPLY mwply, Sint32 volume) {
    SFD_SetOutVol(mwply->sfply, volume);
}
