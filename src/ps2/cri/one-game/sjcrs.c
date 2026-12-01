/* sjcrs: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
extern Sint32 sjcrs_lvl;

// 100% matching!
void SJCRS_Init(void) 
{
    sjcrs_lvl = 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
extern Sint32 sjcrs_lvl;

// 100% matching!
void SJCRS_Lock(void) 
{
    sjcrs_lvl++;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
extern Sint32 sjcrs_lvl;

// 100% matching!
void SJCRS_Unlock(void) 
{
    sjcrs_lvl--;
}
