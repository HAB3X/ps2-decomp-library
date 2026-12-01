/* dvcigetstat: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
void dvci_call_errfn(DVCI dvci, const char *msg);                       

// 100% matching!
CVE_FS_ST dvCiGetStat(void *obj)
{
    DVCI dvci;

    dvci = obj;
    
    if (dvci == NULL) 
    {
        dvci_call_errfn(dvci, "E0092912:handl is null.");
        
        return CVE_FS_ST_IDLE;
    }

    return (CVE_FS_ST)dvci->stat;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 dvCiGetStat(void * dvg_ci) {
    if (dvg_ci == NULL) {
        dvci_call_errfn(dvg_ci, "E0092912:handl is null.");
        return 0;
    }

    return ((DVG_CI)dvg_ci)->unk2;
}
