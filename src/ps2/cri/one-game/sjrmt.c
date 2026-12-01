/* sjrmt: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
void DTX_Finish(void);                                
Sint32 sjrmt_init_cnt;

// 100% matching!
void SJRMT_Finish(void) 
{
    if (--sjrmt_init_cnt == 0) 
    {
        DTX_Finish();
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void SJRMT_Finish() {
    if (--sjrmt_init_cnt == 0) {
        DTX_Finish();
    }
}
