/* adxamp: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching! 
Sint32 ADXAMP_GetExtractNumSmpl(ADXAMP amp) 
{
    return amp->total_exsmpl[0];
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching! 
Float32 ADXAMP_GetFrmLen(ADXAMP amp)
{
    return amp->frm_len;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching! 
Float32 ADXAMP_GetFrmPrd(ADXAMP amp) 
{
    return amp->frm_prd;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching! 
Sint32 ADXAMP_GetSfreq(ADXAMP amp)
{
    return amp->sfreq;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching! 
Sint32 ADXAMP_GetStat(ADXAMP amp)
{
    return amp->stat;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXAMP_SetFrmLen(ADXAMP amp, Float32 len_sec) 
{
    amp->frm_len = len_sec;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXAMP_SetFrmPrd(ADXAMP amp, Float32 prd_sec) 
{
    amp->frm_prd = prd_sec;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXAMP_SetSfreq(ADXAMP amp, Sint32 sfreq) 
{
    amp->sfreq = sfreq;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXAMP_Stop(ADXAMP amp)
{
    amp->stat = 0;
}
