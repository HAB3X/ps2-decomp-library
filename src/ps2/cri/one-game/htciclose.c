/* htciclose: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
// EE
int  sceClose(int fd);     
// CRI
void htCiStopTr(void *obj);                              
void htci_free(HTCI htci);                                
void htci_wait_io(void);                               

// 100% matching!
void htCiClose(void *obj)
{
    HTCI htci;

    htci = obj;
    
    if (htci != NULL)
    {
        if ((htci->stat < 0) || (htci->stat >= 2))
        {
            htCiStopTr(htci);
        }
        
        if (htci->cache == 0) 
        {
            htci_wait_io();
            
            if (sceClose(htci->fd) < 0)
            {
                printf("HTCI: Failed sceClose!\n");
            }
        }
        
        htci->used = FALSE;
        
        htci_free(htci);
    }
}
