/* dvcigetnumtr: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
void dvci_call_errfn(DVCI dvci, const char *msg);        

// 100% matching!
Sint32 dvCiGetNumTr(void *obj)
{
    DVCI dvci;

    dvci = obj;
    
    if (dvci == NULL)
    {
        dvci_call_errfn(dvci, "E0092912:handl is null.");
        
        return 0;
    }

    return dvci->req_nsct * 2048;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 dvCiGetNumTr(DVG_CI handl) {
    if (handl == NULL) {
        dvci_call_errfn(handl, "E0092912:handl is null.");
        return 0;
    }

    if (handl->stat == 1) {
        return handl->unk14 << 11;
    }

    return 0;
}
