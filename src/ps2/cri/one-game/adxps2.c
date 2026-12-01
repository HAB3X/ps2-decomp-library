/* adxps2: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G8
void ADXT_ExecFsSvr(void);               
void ADXT_ExecServer(void);

// 100% matching!
void ADXPS2_ExecServer(void) 
{
    ADXT_ExecServer();
    ADXT_ExecFsSvr();
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G8
// EE
int ChangeThreadPriority(int, int);             
int GetThreadId(void);      
int ReferThreadStatus(int, struct ThreadParam *);               
int ResumeThread(int);
// CRI
static int adxps2_cur_prio;
static int adxps2_cur_tid;
static int volatile adxps2_id_safe;
static Sint32 volatile adxps2_lock_count;
static ADXPS2_TPRM adxps2_save_tprm = { 0 };

// 100% matching!
void ADXPS2_Lock(void)
{
    ThreadParam info; 
    Sint32 th_id;

    if (adxps2_lock_count == 0)
    {
        th_id = GetThreadId();
        
        ReferThreadStatus(th_id, &info);
        
        ChangeThreadPriority(th_id, adxps2_save_tprm.prio_lock);
        
        adxps2_cur_prio = info.currentPriority;
        
        adxps2_cur_tid = th_id;
        
        if (adxps2_id_safe != 0)
        {
            ResumeThread(adxps2_id_safe);
            
            if (adxps2_id_safe != 0)
            {
                
            }
        }
    }
    
    adxps2_lock_count++;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G8
// EE
int *sceGsSyncVCallback(int (*func)(int)); 
// CRI
int ADXPS2_VsyncCallback(int arg);
static int (*adxps2_old_cbf)(int arg);

// 100% matching!
void ADXPS2_RestoreVsyncCallback(void) 
{
    adxps2_old_cbf = (void*)sceGsSyncVCallback(ADXPS2_VsyncCallback);
}

// cc: ee-gcc2.96 -O2 -G0 -g2
/* --------------------------------------------------------------------
 *  External symbols (provided elsewhere in the binary)
 * ------------------------------------------------------------------*/
extern void  adxps2_err_host(void *obj, int ecode);

typedef struct _cvfs_dev CVFS_DEV;
extern CVFS_DEV      D_0055B458;        /* “host:” device descriptor */
extern const void   *htCiGetInterface;  /* HostFS I/F v-table        */

extern void cvFsEntryErrFunc(void (*fn)(void *, int), int dummy);
extern int  cvFsAddDev   (CVFS_DEV *dev, const void *ifp, int arg);
extern int  cvFsSetDefDev(CVFS_DEV *dev);

extern int  htCiSetOpenMode   (int mode);
extern int  htCiSetRootDir    (char *root);
extern int  htCiSetFileSystem64(int enable);
extern int  htCiSetLockHost   (int lock);

/* --------------------------------------------------------------------
 *  Initialise the HOST file-system device for the ADX driver (PS2)
 * ------------------------------------------------------------------*/
void ADXPS2_SetupHostFs(ADXPS2_SPRM_HOST *sprmh) {
    /* Register ADX error handler */
    cvFsEntryErrFunc(adxps2_err_host, 0);
    
    /* Register "host:" device and make it default */
    cvFsAddDev("host:", &htCiGetInterface, 0);
    cvFsSetDefDev("host:");
    
    /* Configure host filesystem parameters */
    if (sprmh != NULL) {
        htCiSetOpenMode(sprmh->rdmode);
        htCiSetRootDir(sprmh->rtdir);
        
        /* Check pad[0] for 64-bit filesystem flag */
        if (*(int *)&sprmh->pad[0] == 0) {
            htCiSetFileSystem64(0);
        } else {
            htCiSetFileSystem64(1);
        }
        
        /* Check pad[4] for lock flag */
        if (*(int *)&sprmh->pad[4] == 0) {
            htCiSetLockHost(0);
        } else {
            htCiSetLockHost(1);
        }
    } else {
        /* Use defaults when sprmh is NULL */
        htCiSetOpenMode(0);
        htCiSetRootDir(NULL);
        htCiSetFileSystem64(0);
        htCiSetLockHost(0);
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G8
// 100% matching!
void ADXPS2_SetupUsvr(void) 
{

}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G8
// 100% matching!
void ADXPS2_Shutdown(void) 
{

}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G8
// EE
int ChangeThreadPriority(int, int);             
int DeleteThread(int);                          
int GetThreadId(void);                             
int SuspendThread(int);
// CRI
static int volatile adxps2_id_adx;
static int volatile adxps2_id_main;
static int volatile adxps2_id_safe;
static int adxps2_main_prio_def;

// 100% matching!
void ADXPS2_ShutdownThrd(void)
{
    SuspendThread(adxps2_id_adx);
    
    adxps2_id_adx;
    
    DeleteThread(adxps2_id_adx);
    
    adxps2_id_adx;
    
    SuspendThread(adxps2_id_safe);
    
    adxps2_id_safe;
    
    DeleteThread(adxps2_id_safe);
    
    adxps2_id_safe;
    
    adxps2_id_main = GetThreadId();
    
    ChangeThreadPriority(adxps2_id_main, adxps2_main_prio_def);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
// EE
extern int ChangeThreadPriority(int, int);             
extern int GetThreadId(void);                           
extern int SuspendThread(int);   
// CRI 
extern Sint32 adxps2_cur_prio;
extern volatile Sint32 adxps2_id_safe;
extern volatile Sint32 adxps2_lock_count;

// 100% matching!
void ADXPS2_Unlock(void)
{
    adxps2_lock_count--;
    
    if (adxps2_lock_count == 0) 
    {
        if (adxps2_id_safe != 0) 
        {
            SuspendThread(adxps2_id_safe);
            
            if (adxps2_id_safe)
            {
                // probably some debug code that
                // has been optimized out
            }
        }
        
        ChangeThreadPriority(GetThreadId(), adxps2_cur_prio);
    }
    
    if (adxps2_lock_count < 0) 
    {
        adxps2_lock_count = 0;
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G8
// EE
int ChangeThreadPriority(int, int);             
int GetThreadId(void);                           
int SuspendThread(int);   
// CRI 
static int adxps2_cur_prio;
static int volatile adxps2_id_safe;
static Sint32 volatile adxps2_lock_count;

// 100% matching!
void ADXPS2_Unlock(void)
{
    adxps2_lock_count--;
    
    if (adxps2_lock_count == 0) 
    {
        if (adxps2_id_safe != 0) 
        {
            SuspendThread(adxps2_id_safe);
            
            if (adxps2_id_safe != 0)
            {
                
            }
        }
        
        ChangeThreadPriority(GetThreadId(), adxps2_cur_prio);
    }
    
    if (adxps2_lock_count < 0) 
    {
        adxps2_lock_count = 0;
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G8
// EE
int iWakeupThread(int);                           
// CRI
static int (*adxps2_old_cbf)(int arg);
static Sint32 volatile adxps2_exec_svr;
static int volatile adxps2_id_adx;
static long unsigned int volatile adxps2_vcnt;

// 100% matching!
int ADXPS2_VsyncCallback(int arg)
{
    if ((adxps2_exec_svr == 0) && (adxps2_id_adx != 0)) 
    {
        iWakeupThread(adxps2_id_adx);
    }
    
    adxps2_vcnt++;
    
    if (adxps2_old_cbf != NULL) 
    {
        return adxps2_old_cbf(arg);
    }
    
    return 0;
}
