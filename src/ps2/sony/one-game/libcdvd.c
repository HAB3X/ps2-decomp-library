/* libcdvd: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -G0
#define sceCdCbfunc D_00402F00

extern void *sceCdCbfunc;

int *sceCdCallback(void (*func)(int)) {
    int *oldFunc;
    
    if (sceCdSync(1) == 0)
    {
        DIntr();
        oldFunc = sceCdCbfunc;
        sceCdCbfunc = (int *)func;
        EIntr();

        return oldFunc;
    }

    return NULL;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
extern void *D_00150F80;
extern int D_00150F84;

int *sceCdCallback(void (*func)(int)) {
    int was_enabled;
    int *oldFunc;
    
    if (sceCdSync(1) == 0)
    {
        was_enabled = DIntr();
        oldFunc = D_00150F80;
        D_00150F80 = func;
        asm volatile("sw $gp,%0": : "m" (D_00150F84));

        if (was_enabled) {
            EIntr();
        }

        return oldFunc;
    }

    return NULL;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
typedef enum {
     CDVD_ST_CMD_START = 1,
     CDVD_ST_CMD_READ,
     CDVD_ST_CMD_STOP,
     CDVD_ST_CMD_SEEK,
     CDVD_ST_CMD_INIT,
     CDVD_ST_CMD_STAT,
     CDVD_ST_CMD_PAUSE,
     CDVD_ST_CMD_RESUME,
     CDVD_ST_CMD_SEEKF
 } CdvdStCmd_t;
 
typedef struct {
    u_char trycount;
    u_char spindlctrl;
    u_char datapattern;
    u_char pad;
} sceCdRMode;

int sceCdStream (int lbn, int nsectors, void *buf, CdvdStCmd_t cmd, sceCdRMode *rm); 

extern /*static*/ int D_003478F0;
extern /*static*/ sceCdRMode D_004031D8;

#define stm_status D_003478F0
#define dum_mode D_004031D8

int sceCdStInit(int bufmax, int bankmax,  void *bufaddr)
{
    stm_status = 0;
    
    return sceCdStream(bufmax, bankmax, bufaddr, 5, &dum_mode);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
int sceCdStream (int lbn, int nsectors, void *buf, CdvdStCmd_t cmd, sceCdRMode *rm);                  
extern sceCdRMode D_004031D8;

#define dum_mode D_004031D8

int sceCdStSeek(u_int lbn)
{
    return sceCdStream(lbn, 0, NULL, CDVD_ST_CMD_SEEK, &dum_mode);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
int sceCdStream (int lbn, int nsectors, void *buf, CdvdStCmd_t cmd, sceCdRMode *rm);                  
extern sceCdRMode D_004031D8;

#define dum_mode D_004031D8

int sceCdStSeekF(u_int lbn)
{
    return sceCdStream(lbn, 0, NULL, CDVD_ST_CMD_SEEKF, &dum_mode);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
int sceCdStream (int lbn, int nsectors, void *buf, CdvdStCmd_t cmd, sceCdRMode *rm); 
extern int D_003478F0;

#define stm_status D_003478F0

int sceCdStStart(u_int lbn, sceCdRMode *mode)
{
    stm_status = 1;
    
    return sceCdStream(lbn, 0, NULL, CDVD_ST_CMD_START, mode);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
int sceCdStream (int lbn, int nsectors, void *buf, CdvdStCmd_t cmd, sceCdRMode *rm); 
extern int D_003478F0;
extern sceCdRMode D_004031D8;

#define stm_status D_003478F0
#define dum_mode D_004031D8

int sceCdStStop(void)
{
    stm_status = 0;
    
    return sceCdStream(0, 0, NULL, CDVD_ST_CMD_STOP, &D_004031D8);
}
