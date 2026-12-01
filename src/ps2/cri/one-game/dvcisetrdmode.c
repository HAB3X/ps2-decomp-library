/* dvcisetrdmode: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
sceCdRMode dvg_ci_cdrmode;

// 100% matching!
void dvCiSetRdMode(Sint32 nrtry, Sint32 speed, Sint32 dtype)
{
    dvg_ci_cdrmode.trycount = nrtry;
    
    dvg_ci_cdrmode.spindlctrl = speed;
    
    dvg_ci_cdrmode.datapattern = dtype;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void dvCiSetRdMode(Sint32 trycount, Sint32 spindlctrl, Sint32 datapattern, Sint32 rdmode) {
    dvg_ci_cdrmode.trycount = trycount;
    dvg_ci_cdrmode.spindlctrl = spindlctrl;
    dvg_ci_cdrmode.datapattern = datapattern;
    dvg_ci_rdmode = rdmode;
}
