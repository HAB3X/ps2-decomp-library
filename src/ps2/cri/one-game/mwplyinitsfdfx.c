/* mwplyinitsfdfx: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2 -G0
extern s32 volatile mwg_vcnt;
extern Char8* volatile mwsfd_dummy;
extern s32 mwsfd_init_cnt;
extern s32 mwsfd_init_flag;
extern void* mwsflib_LscErrFunc;

extern Char8* mwsflib_GetVersionStr();
extern Sint32 mwPlySfdInit(Sint32 video_frequency);
extern void mwsflib_InitLibWork(MwsfdInitPrm* iprm);
extern void ADXT_Init();
extern void SJRBF_Init();
extern void SJMEM_Init();
extern void SJUNI_Init();
extern Sint32 MWSTM_InitStatic();
extern s32 MWSFLIB_Lock();
extern void MWSFLIB_Unlock(s32);
extern void MWSFSVM_Init();
extern void mwsflib_SetDefCond(MwsfdInitPrm*);
extern void mwsflib_SetSvrFunc(MwsfdInitPrm*);
extern void MWSFSVM_Error(Char8*);
extern void MWSFLIB_SetErrCode(Sint32);
extern void LSC_Init();
extern void LSC_EntryErrFunc(void*, void*);
extern void MWSFSFX_Init();

void mwPlyInitSfdFx(MwsfdInitPrm* iprm) {
    Sint32 lock;
    Sint32 video_frequency;

    if (iprm == NULL) {
        MWSFSVM_Error("E1122611 mwPlyInitSfdFx: iprm is NULL.");
        return;
    }
    
    mwsfd_dummy = mwsflib_GetVersionStr();
    MWSFSVM_Init();
    
    video_frequency = iprm->disp_latency - 2;
    if (video_frequency < 0) {
        video_frequency = 0;
    }
    iprm->disp_latency = video_frequency;
    
    if (!mwsfd_init_cnt) {
        ADXT_Init();
        SJRBF_Init();
        SJMEM_Init();
        SJUNI_Init();
        
        if (MWSTM_InitStatic() != OK) {
            MWSFLIB_SetErrCode(-0x65);
            MWSFSVM_Error("E2005 mwPlyInitSfdFx: can\'t init GSC");
        }
        
        lock = MWSFLIB_Lock();
        mwsflib_InitLibWork(iprm);
        
        mwg_vcnt = 0;
        if (mwPlySfdInit(iprm->vhz * 1000.0f + 0.5) != OK) {
            MWSFSVM_Error("ERR20010421A : mwPlyInitSfdFx");
        }
        
        mwsfd_init_flag = 1;
        mwsflib_SetDefCond(iprm);
        mwsflib_SetSvrFunc(iprm);
        LSC_Init();
        LSC_EntryErrFunc(&mwsflib_LscErrFunc, NULL);
        MWSFSFX_Init();
        MWSFLIB_Unlock(lock);
    }
    mwsfd_init_cnt++;
}
