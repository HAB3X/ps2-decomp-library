/* htcigetstat: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
void htci_call_errfn(HTCI htci, char *msg);               

// 100% matching!
CVE_FS_ST htCiGetStat(void *obj)
{
    HTCI htci;

    htci = obj;
    
    if (htci == NULL)
    {
        htci_call_errfn(NULL, "E0092712:handl is null.");
        
        return CVE_FS_ST_IDLE;
    }
    
    return (CVE_FS_ST)htci->stat;
}
