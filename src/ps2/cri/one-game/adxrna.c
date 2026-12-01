/* adxrna: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXRNA_ClearBuf(ADXRNA rna)
{

}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
PS2RNA PS2RNA_Create(SJ *sj, Sint32 maxnch);                             

// 100% matching!
ADXRNA ADXRNA_Create(SJ *sj, Sint32 maxnch)
{
    return PS2RNA_Create(sj, maxnch);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void PS2RNA_Destroy(PS2RNA ps2rna);                          
void PS2RNA_SetPlaySw(PS2RNA rna, Sint32 sw);                             
void PS2RNA_SetTransSw(PS2RNA rna, Sint32 sw);                      

// 100% matching!
void ADXRNA_Destroy(ADXRNA rna)
{
    PS2RNA_SetPlaySw(rna, 0);
    PS2RNA_SetTransSw(rna, 0);
    
    PS2RNA_Destroy(rna);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 PS2RNA_DiscardData(PS2RNA rna, Sint32 nsmpl);                     

// 100% matching!
Sint32 ADXRNA_DiscardData(ADXRNA rna, Sint32 nsmpl)
{
    return PS2RNA_DiscardData(rna, nsmpl);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void PS2RNA_ExecServer(void);                     

// 100% matching!
void ADXRNA_ExecServer(void) 
{
    PS2RNA_ExecServer();
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void PS2RNA_Finish(void);                         

// 100% matching!
void ADXRNA_Finish(void)
{
    PS2RNA_Finish();
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 PS2RNA_GetBitPerSmpl(PS2RNA rna);                   

// 100% matching!
Sint32 ADXRNA_GetBitPerSmpl(ADXRNA rna) 
{
    return PS2RNA_GetBitPerSmpl(rna);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 PS2RNA_GetNumData(PS2RNA rna);                          

// 100% matching!
Sint32 ADXRNA_GetNumData(ADXRNA rna)
{
    return PS2RNA_GetNumData(rna);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 PS2RNA_GetNumRoom(PS2RNA rna);                         

// 100% matching!
Sint32 ADXRNA_GetNumRoom(ADXRNA rna) 
{
    return PS2RNA_GetNumRoom(rna);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 PS2RNA_GetOutPan(PS2RNA rna, Sint32 chno);                         

// 100% matching!
Sint32 ADXRNA_GetOutPan(ADXRNA rna, Sint32 chno)
{
    return PS2RNA_GetOutPan(rna, chno);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 PS2RNA_GetOutVol(PS2RNA rna);                         

// 100% matching!
Sint32 ADXRNA_GetOutVol(ADXRNA rna)
{
    return PS2RNA_GetOutVol(rna);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 PS2RNA_GetSfreq(PS2RNA rna);                            

// 100% matching!
Sint32 ADXRNA_GetSfreq(ADXRNA rna)
{
    return PS2RNA_GetSfreq(rna);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void PS2RNA_GetTime(PS2RNA rna, Sint32 *ncount, Sint32 *tscale);                   

// 100% matching!
void ADXRNA_GetTime(ADXRNA rna, Sint32 *ncount, Sint32 *tscale)
{
    PS2RNA_GetTime(rna, ncount, tscale);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void PS2RNA_Init(void);                    

// 100% matching!
void ADXRNA_Init(void)
{
    PS2RNA_Init();
}

// cc: ee-gcc2.96 -O2 -G0 -g2
// void PS2RNA_Init();

void ADXRNA_Init() {
    PS2RNA_Init();
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void PS2RNA_SetBitPerSmpl(PS2RNA rna, Sint32 bps);               

// 100% matching!
void ADXRNA_SetBitPerSmpl(ADXRNA rna, Sint32 bps)
{
    PS2RNA_SetBitPerSmpl(rna, bps);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void PS2RNA_SetNumChan(PS2RNA rna, Sint32 nch);                      

// 100% matching!
void ADXRNA_SetNumChan(ADXRNA rna, Sint32 nch) 
{
    PS2RNA_SetNumChan(rna, nch);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void PS2RNA_SetOutPan(PS2RNA rna, Sint32 chno, Sint32 pan);                    

// 100% matching!
void ADXRNA_SetOutPan(ADXRNA rna, Sint32 chno, Sint32 pan)
{
    PS2RNA_SetOutPan(rna, chno, pan);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void PS2RNA_SetOutVol(PS2RNA rna, Sint32 vol);                   

// 100% matching!
void ADXRNA_SetOutVol(ADXRNA rna, Sint32 vol)
{
    PS2RNA_SetOutVol(rna, vol);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXRNA_SetPcmType(ADXRNA rna, Sint32 type)
{

}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void PS2RNA_SetPlaySw(PS2RNA rna, Sint32 sw);                            

// 100% matching!
void ADXRNA_SetPlaySw(ADXRNA rna, Sint32 sw)
{
    PS2RNA_SetPlaySw(rna, sw);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void PS2RNA_SetSfreq(PS2RNA rna, Sint32 sfreq);                         

// 100% matching!
void ADXRNA_SetSfreq(ADXRNA rna, Sint32 sfreq)
{
    PS2RNA_SetSfreq(rna, sfreq);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void PS2RNA_SetStartSmpl(PS2RNA rna, Sint32 nsmpl); 

// 100% matching!
void ADXRNA_SetStartSmpl(ADXRNA rna, Sint32 nsmpl) 
{
    PS2RNA_SetStartSmpl(rna, nsmpl);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 PS2RNA_SetStmHdInfo(PS2RNA rna, void *snddat); 

// 100% matching!
Sint32 ADXRNA_SetStmHdInfo(ADXRNA rna, void *snddat)
{
    PS2RNA_SetStmHdInfo(rna, snddat);
    
    return 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXRNA_SetTotalNumSmpl(ADXRNA rna, Sint32 nsmpl)
{

}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void PS2RNA_SetTransSw(PS2RNA rna, Sint32 sw);                            

// 100% matching!
void ADXRNA_SetTransSw(ADXRNA rna, Sint32 sw)
{
    PS2RNA_SetTransSw(rna, sw);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void ADXRNA_SetWavFname(ADXRNA rna, const Sint8 *fname)
{

}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void PS2RNA_Start(PS2RNA rna);                  

// 100% matching!
void ADXRNA_Start(ADXRNA rna)
{
    PS2RNA_Start(rna);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void PS2RNA_Stop(PS2RNA rna); 

// 100% matching!
void ADXRNA_Stop(ADXRNA rna)
{
    PS2RNA_Stop(rna);
}
