/* adxcrs: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
extern Sint32 adxcrs_lvl;

// 100% matching!
void ADXCRS_Init(void) 
{
    adxcrs_lvl = 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
extern void ADXPS2_Lock(void);                            
extern Sint32 adxcrs_lvl;

// 100% matching!
void ADXCRS_Lock(void)
{
    if (adxcrs_lvl == 0)
    {
        ADXPS2_Lock();
    }
    
    adxcrs_lvl++;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
extern void ADXPS2_Unlock(void);                              
extern Sint32 adxcrs_lvl;

// 100% matching!
void ADXCRS_Unlock(void) 
{
    adxcrs_lvl--;
    
    if (adxcrs_lvl == 0) 
    {
        ADXPS2_Unlock();
    }
}
