/* sfset: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2 -G0
Sint32 SFSET_GetCond(SF_PLY_OBJ* sfd, Sint32 index) {
    return sfd->conds[index];
}

// cc: ee-gcc2.96 -O2 -g2 -G0
void SFSET_SetCond(SF_PLY_OBJ* sfply, Sint32 index, Sint32 value) {
    if (sfset_IsCondValid(sfply, index, value)) {
        sfply->conds[index] = value;
    }
}
