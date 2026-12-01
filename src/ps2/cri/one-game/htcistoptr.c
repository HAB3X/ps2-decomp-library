/* htcistoptr: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
// EE
int  sceIoctl(int fd, int req, void *);  
// CRI
void htci_call_errfn(HTCI htci, char *msg);                            
void htci_wait(void);                                

// 100% matching!
void htCiStopTr(void *obj)
{
    HTCI htci;
	Sint32 cnt;

    htci = obj;

    if (htci == NULL) 
    {
        htci_call_errfn(NULL, "E0092712:handl is null.");
        return;
    }
    
    if (htci->stat != 0) 
    {
        if ((htci->stat == 2) && (htci->end_fg == TRUE)) 
        {
            for (cnt = 0; cnt < 20; cnt++) 
            {
                sceIoctl(htci->fd, SCE_FS_EXECUTING, &htci->end_fg);
                
                if (htci->end_fg == FALSE) 
                {
                    break;
                }
                
                htci_wait();
            }
        }
        
        htci->stat = 0;
    }
}
