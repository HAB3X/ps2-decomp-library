/* sfply: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2 -G0 -g3
extern Sint32 sfply_vbin_nest;
extern void sfply_ChkCondDfl();

void SFPLY_Init() {
    sfply_ChkCondDfl();
    sfply_vbin_nest = 0;
}

// cc: ee-gcc2.96 -O2 -G0
extern Sint32 sfply_vbin_nest;

Bool SFPLY_IsPeriodVbin(void) {
    return sfply_vbin_nest > 0;
}
