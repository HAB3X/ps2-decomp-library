/* adxf: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
void ADXERR_CallErrFunc1(const Sint8 *msg);             
void ADXF_Close(ADXF adxf);                    
ADXF ADXF_Open(Char8 *fname, void *atr);                           
Sint32 adxf_ChkPrmPt(Sint32 ptid, void *ptinfo);                       
Sint32 adxf_LoadData(ADXF adxf, Sint32 nsct, void *rdbuf);                   
ADXF_PTINFO *adxf_ptinfo[ADXF_PART_MAX];
static Sint32 work[2112];
static Sint32 *buf;
static Sint8 *wrk32;

// 100% matching!
Sint32 ADXF_AddPartition(Sint32 ptid, Char8 *fname, void *ptinfo, Sint32 nfile)
{
	Sint32 ret;
	Sint32 flno;
	Sint32 adno;
	Sint32 pos;
	Sint32 rderr;
	ADXF_ADD_INFO *infotbl;
	ADXF_ADD_INFO *ftbl;
	ADXF adxf;
    ADXF_PTINFO* info;

    ret = adxf_ChkPrmPt(ptid, ptinfo);
    
    if (ret < ADXF_ERR_OK) 
    {
        return ret;
    }
    
    info = ptinfo;
    
    adxf = ADXF_Open(fname, NULL);
    
    if (adxf == NULL) 
    {
        ADXERR_CallErrFunc1((const Sint8*)"E9040808:can't open.(ADXF_AddPartition)");
        
        return ADXF_ERR_FATAL;
    }
    
    info->next = adxf_ptinfo[ptid];
    
    adxf_ptinfo[ptid] = info;

    ret = ADXF_ERR_FATAL;

    strncpy((char*)info->fname, fname, ADXF_FNAME_MAX);

    ftbl = (ADXF_ADD_INFO*)&info->top;
    
    info->type = 1;

    buf = (Sint32*)(((Uint32)work + ADXF_DEF_DMA_ALIGN) & ~0x3F); 
    
    wrk32 = (Sint8*)(((Uint32)work + ADXF_DEF_DMA_ALIGN) & ~0x3F);

    flno = 0;

    adno = 0;

    info->nfile = 0;

    for (rderr = 0; rderr < 3; ) 
    {
        if (adxf_LoadData(adxf, 1, buf) > 0) 
        { 
            pos = 0;
            
            if (info->nfile == 0) 
            {
                pos++;
                
                if (buf[pos] > ADXF_FILE_MAX) 
                {
                    buf[pos] = ADXF_FILE_MAX;
                    
                    ret = ADXF_ERR_AFS_FILE;
                    
                    ADXERR_CallErrFunc1((const Sint8*)"E9040810:file is broken.(ADXF_LoadPartition)");
                    goto label;
                }
                else 
                {
                    info->nfile = (nfile >= buf[pos]) ? buf[pos] : nfile;
                    
                    pos++;
                }
            }   
            
            for ( ; pos < ADXF_DEF_REQ_RD_SCT; ) 
            {
                if (buf[pos] == 0) 
                {
                    pos += 2;
                } 
                else 
                {
                    infotbl = &ftbl[adno++];
                    
                    infotbl->flid = flno;
                    
                    infotbl->ofst = (buf[pos++] + (ADXF_DEF_SCT_SIZE - 1)) / ADXF_DEF_SCT_SIZE;
                    infotbl->fnsct = (buf[pos++] + (ADXF_DEF_SCT_SIZE - 1)) / ADXF_DEF_SCT_SIZE;
                }
                
                flno++;
                
                if (flno >= info->nfile) 
                {
                    ret = ADXF_ERR_OK;
                    goto label;
                }
            }
            
            rderr = 0;
        }
        else 
        {
             rderr++;                                                                            
        }
    }

    if (rderr == 3)
    {
        ADXERR_CallErrFunc1((const Sint8*)"E9040809:read error.(ADXF_LoadPartition)");
    }
    
label:
    info->nentry = adno;
    
    info->size = info->next->size;
    
    info->size += 276 + (info->nentry * 8); // 276 should be size of ADXF_PTINFO, but something doesn't match
    
    ADXF_Close(adxf);
    
    return ret;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
void ADXCRS_Lock(void);                                
void ADXCRS_Unlock(void);                              
Sint32 ADXF_Stop(ADXF adxf);                            
void ADXSTM_Close(ADXSTM stm);                             
void adxf_SetCmdHstry(Sint32 cmdid, Sint32 fg, Sint32 prm0, Sint32 prm1, Sint32 prm2);          

// 100% matching!
void ADXF_Close(ADXF adxf)
{
    adxf_SetCmdHstry(3, 0, (Sint32)adxf, -1, -1);
    
    if (adxf != NULL) 
    {
        ADXCRS_Lock();
        
        if (adxf->stat == ADXF_STAT_READING) 
        {
            ADXF_Stop(adxf);
        }
        
        if (adxf->stm != NULL) 
        {
            ADXSTM_Close(adxf->stm);
        }
        
        memset(adxf, 0, sizeof(ADX_FS));
        
        ADXCRS_Unlock();
        
        adxf_SetCmdHstry(3, 1, (Sint32)adxf, -1, -1);
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXSTM_Destroy(ADXSTM);                            /* extern */

void ADXF_Close(ADXF adxf) {
    ADXSTM stm;

    adxf_SetCmdHstry(3, 0, (s32) adxf, -1, -1);

    if (adxf == NULL) {
        return;
    }

    if (adxf->stat == 2) {
        ADXF_Stop(adxf);
    }
    
    stm = adxf->stm;

    if (stm != NULL) {
        adxf->used = 0;
        adxf->stm = NULL;
        ADXSTM_ReleaseFile(stm);
        ADXSTM_Destroy(stm);
    }

    memset(adxf, 0, sizeof(ADX_FS));
    adxf_SetCmdHstry(3, 1, (s32) adxf, -1, -1);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
extern void ADXF_Close(ADXF adxf);                        
extern ADXF_OBJ adxf_obj[ADXF_OBJ_MAX];

void ADXF_CloseAll(void)
{
    int i;

    for (i = 0; i < 16; i++)
    {
        if (adxf_obj[i].used == 1) 
        {
            ADXF_Close(&adxf_obj[i]);
        }
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
void ADXF_Close(ADXF adxf);                        
ADX_FS adxf_obj[ADXF_OBJ_MAX];

// 100% matching!
void ADXF_CloseAll(void)
{
    Sint32 i;

    for (i = 0; i < ADXF_OBJ_MAX; i++)
    {
        if (adxf_obj[i].used == TRUE) 
        {
            ADXF_Close(&adxf_obj[i]);
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXF_CloseAll() {
    Sint32 i;

    for (i = 0; i < ADXF_OBJ_MAX; i++) {
        if (adxf_obj[i].used == 1) {
            ADXF_Close(&adxf_obj[i]);
        }
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
extern void ADXCRS_Lock(void);                            
extern void ADXCRS_Unlock(void);                             
extern void adxf_ExecOne(ADXF adxf);                              
extern ADXF_OBJ adxf_obj[ADXF_OBJ_MAX];

void ADXF_ExecServer(void)
{
    int i;
    
    ADXCRS_Lock();

    for (i = 0; i < ADXF_OBJ_MAX; i++)
    {
        if (adxf_obj[i].used == 1)
        {
            adxf_ExecOne(&adxf_obj[i]);
        }
    }

    ADXCRS_Unlock();
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXF_ExecServer() {
    Sint32 i;

    ADXCRS_Lock();

    for (i = 0; i < ADXF_OBJ_MAX; i++) {
        if (adxf_obj[i].used == 1) {
            adxf_ExecOne(&adxf_obj[i]);
        }
    }

    ADXCRS_Unlock();
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
void ADXF_CloseAll(void);
static ADXF_CMD_HSTRY adxf_cmd_hstry[ADXF_CMD_HSTRY_MAX];
static Uint16 adxf_cmd_ncall[ADXF_CMD_NUM_MAX];
static Sint32 adxf_flno;
static Sint32 adxf_hstry_no;
static ADXF adxf_ldptnw_hn;
static Sint32 adxf_ldptnw_ptid;
static ADX_FS adxf_obj[ADXF_OBJ_MAX];
static Sint32 adxf_ocbi_fg;
static ADXF_PTINFO *adxf_ptinfo[ADXF_PART_MAX];
static Sint32 adxf_init_cnt;

// 100% matching!
void ADXF_Finish(void)
{
    if (--adxf_init_cnt == 0)
    {
        ADXF_CloseAll();

        adxf_ldptnw_ptid = -1; 
        adxf_ldptnw_hn = NULL;

        adxf_flno = 0;

        adxf_ocbi_fg = 0;
        
        adxf_hstry_no = 0;
        
        memset(adxf_cmd_ncall, 0, sizeof(adxf_cmd_ncall));
        memset(adxf_cmd_hstry, ADXF_CMD_HSTRY_MAX - 1, sizeof(adxf_cmd_hstry));
        memset(adxf_ptinfo, 0, sizeof(adxf_ptinfo)); 
        memset(adxf_obj, 0, sizeof(adxf_obj));
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
extern s32 adxf_flno;
extern s32 adxf_init_cnt;

void ADXF_Finish() {
    if (--adxf_init_cnt == 0) {
        ADXF_CloseAll();
        adxf_ldptnw_ptid = -1;
        adxf_ldptnw_hn = NULL;
        adxf_flno = 0;
        adxf_ocbi_fg = 0;
        adxf_hstry_no = 0;
        memset(adxf_cmd_ncall, 0, sizeof(adxf_cmd_ncall));
        memset(adxf_cmd_hstry, 0xFF, sizeof(adxf_cmd_hstry));
        memset(adxf_ptinfo, 0, sizeof(adxf_ptinfo));
        memset(adxf_obj, 0, sizeof(adxf_obj));
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Char8* ADXF_GetFnameFromPt(Sint32 ptid) {
    return adxf_ptinfo[ptid]->fname;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
void ADXERR_CallErrFunc1(const Sint8 *msg);                        

// 100% matching!
Sint32 ADXF_GetFsizeByte(ADXF adxf)
{
    if (adxf == NULL) 
    {
        ADXERR_CallErrFunc1((const Sint8*)"E9040829:'adxf' is NULL.(ADXF_GetFsizeByte)");
        
        return ADXF_ERR_PRM;
    }
    
    return adxf->fsize;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
void ADXERR_CallErrFunc1(const Sint8 *msg);         

// 100% matching!
Sint32 ADXF_GetFsizeSct(ADXF adxf)
{
    if (adxf == NULL) 
    {
        ADXERR_CallErrFunc1((const Sint8*)"E9040828:'adxf' is NULL.(ADXF_GetFsizeSct)");
        
        return ADXF_ERR_PRM;
    }
    
    return adxf->fnsct;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
s32 ADXSTM_GetFileSct(void*);                       /* extern */
s32 ADXSTM_GetStat(void*);                          /* extern */
s32 ADXSTM_OpenCvfs(void*);                           /* extern */

s32 ADXF_GetFsizeSct(ADXF adxf) {
    if (adxf == NULL) {
        ADXERR_CallErrFunc1("E9040828:'adxf' is NULL.(ADXF_GetFsizeSct)");
        return -3;
    }

    if (adxf->fnsct > 0xFFFFE) {
        ADXSTM_OpenCvfs(adxf->stm);

        if (ADXSTM_GetStat(adxf->stm) == 4) {
            return -5;
        }
    }

    return adxf->fnsct = ADXSTM_GetFileSct(adxf->stm);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
ADXF_PTINFO *adxf_ptinfo[ADXF_PART_MAX];

// 100% matching!
Sint32 ADXF_GetPtinfoSize(Sint32 ptid)
{
    ADXF_PTINFO *info;

    info = adxf_ptinfo[ptid];
    
    return info->size;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
void ADXERR_CallErrFunc1(const Sint8 *msg);                      
Sint32 ADXF_GetStat(ADXF adxf);                             
Sint32 ADXF_ReadNw32(ADXF adxf, Sint32 nsct, void *buf);               
void adxf_CloseLdptnwHn(void);      
Sint32 adxf_flno;
ADXF adxf_ldptnw_hn;
Sint32 adxf_ldptnw_ptid;
ADXF_PTINFO *adxf_ptinfo[ADXF_PART_MAX];
static Sint32 *buf;

// 100% matching!
Sint32 ADXF_GetPtStat(Sint32 ptid) 
{
    Uint16 *infotbl;
	Uint16 *ftbl;
	ADXF_PTINFO *info;
	Sint32 stat;
	Sint32 pos;

    if (ptid != adxf_ldptnw_ptid) 
    {
        ADXERR_CallErrFunc1((const Sint8*)"E0041303:illigal parameter 'ptid'.(ADXF_GetPtStat)");
        
        return ADXF_ERR_PRM;
    }
    
    stat = ADXF_GetStat(adxf_ldptnw_hn);
    
    if (stat == ADXF_STAT_READEND)
    {
        info = adxf_ptinfo[ptid];

        infotbl = (Uint16*)&info->top;
        
        ftbl = &infotbl[1];
        
        if (info->nfile == 0) 
        {
            if (memcmp(buf, "AFS", 3) != 0)
            {
                ADXERR_CallErrFunc1((const Sint8*)"E0040701:Illigal format(not AFS).(ADXF_GetPtStat)");
                
                adxf_CloseLdptnwHn();
                
                return ADXF_STAT_ERROR;
            }
            
            if (((Sint32*)buf)[1] > ADXF_FILE_MAX)
            {
                ADXERR_CallErrFunc1((const Sint8*)"E0040702:Illigal number of file.(ADXF_GetPtStat)");
                
                adxf_CloseLdptnwHn();
                
                return ADXF_STAT_ERROR;
            }
            
            info->nfile = info->nentry = ((Uint32*)buf)[1];
            
            info->size = (((Uint32)info->nfile + 140) / 2) * 4;
            
            *(Uint16*)&info->top = ((Sint32*)buf)[2] / ADXF_DEF_SCT_SIZE;
            
            pos = 3;
        }
        else 
        {
            pos = 1;
        }
        
        for ( ; pos < ADXF_DEF_REQ_RD_SCT; pos += 2)
        {
            ftbl[adxf_flno++] = (((Sint32*)buf)[pos] + (ADXF_DEF_SCT_SIZE - 1)) / ADXF_DEF_SCT_SIZE;
            
            if (adxf_flno >= info->nfile) 
            {
                stat = ADXF_STAT_READEND;
                
                adxf_CloseLdptnwHn();
                break;
            }
        }
        
        if (pos < ADXF_DEF_REQ_RD_SCT)
        {
            return stat;
        }
        
        if (ADXF_ReadNw32(adxf_ldptnw_hn, 1, buf) < 0) 
        {
            stat = ADXF_STAT_ERROR;
            
            adxf_CloseLdptnwHn();
        } 
        else 
        {
            stat = adxf_ldptnw_hn->stat;
        }
    }
    
    return stat;
}

// cc: ee-gcc2.9-991111-01-dtls13010 -O2 -g2 -G0 -Wunused
extern void ADXERR_CallErrFunc1(Char8* err_msg);                        
extern Sint32 ADXF_GetStat(ADXF adxf);                             
extern Sint32 ADXF_ReadNw32(ADXF adxf, Sint32 nsct, void *buf);               
extern void adxf_CloseLdptnwHn(void);      
extern Sint32 adxf_flno;
extern ADXF adxf_ldptnw_hn;
extern Sint32 adxf_ldptnw_ptid;
extern ADXF_PTINFO* adxf_ptinfo[ADXF_PART_MAX];
extern void* buf;

Sint32 ADXF_GetPtStat(Sint32 ptid) 
{
    short* temp_a1;
    int var_t0;
    Sint32 var_s2;
    ADXF_PTINFO* temp_s1;

    if (ptid != adxf_ldptnw_ptid) {
        ADXERR_CallErrFunc1("E0041303:illigal parameter 'ptid'.(ADXF_GetPtStat)");
        return -3;
    }
    var_s2 = ADXF_GetStat(adxf_ldptnw_hn);
    if (var_s2 == 3) {
        temp_s1 = adxf_ptinfo[ptid];
        temp_a1 = temp_s1->btm;
        if (temp_s1->nfile == 0) {
            if (memcmp(buf, "AFS", 3) != 0) {
                ADXERR_CallErrFunc1("E0040701:Illigal format(not AFS).(ADXF_GetPtStat)");
                adxf_CloseLdptnwHn();
                return 4;
            }
            if (((int*)buf)[1] > 0x10000) {
                ADXERR_CallErrFunc1("E0040702:Illigal number of file.(ADXF_GetPtStat)");
                adxf_CloseLdptnwHn();
                return 4;
            }
            
            temp_s1->nfile = temp_s1->nentry = ((unsigned int*)buf)[1];
            temp_s1->size = (((unsigned)temp_s1->nfile + 0x8C) >> 1) * 4;
            temp_s1->top = ((int*)buf)[2] / 2048;
            var_t0 = 3;
        } else {
            var_t0 = 1;
        }
        
        for (; var_t0 < 0x200; var_t0 += 2) {
            temp_a1[adxf_flno++] = (((int*)buf)[var_t0] + 2047) / 2048;
            if (adxf_flno >= temp_s1->nfile) {
                var_s2 = 3;
                adxf_CloseLdptnwHn();
                break;
            }
        }
        
        if (var_t0 < 0x200) {
            return var_s2;
        }
        
        if (ADXF_ReadNw32(adxf_ldptnw_hn, 1, buf) < 0) {
            var_s2 = 4;
            adxf_CloseLdptnwHn();
        } else {
            var_s2 = adxf_ldptnw_hn->stat;
        }
    }
    
    return var_s2;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 ADXF_GetPtStat(Sint32 ptid) {
    return ADXF_GetPtStatEx(ptid);
}

// cc: ee-gcc2.96 -O2 -G0 -g2
/*
 * ADXF_GetPtStatEx - Get partition table load status (extended version)
 * 
 * Returns the current status of a partition table loading operation.
 * Processes AFS (ADX File System) partition data and populates the partition info structure.
 *
 * Parameters:
 *   ptid - Partition table ID to query
 *
 * Returns:
 *   ADXF_STAT_STOP, ADXF_STAT_READING, ADXF_STAT_READEND, ADXF_STAT_ERROR, or ADXF_ERR_PRM
 */

#define READ_BUF_INT32(i) ((((Uint8 *)adxf_ldpt_buf)[((i) * 4) + 0] << 0) | (((Uint8 *)adxf_ldpt_buf)[((i) * 4) + 1] << 8) | (((Uint8 *)adxf_ldpt_buf)[((i) * 4) + 2] << 16) | (((Uint8 *)adxf_ldpt_buf)[((i) * 4) + 3] << 24))
void adxf_CloseLdptnwHn() {}

s32 ADXF_GetPtStatEx(s32 ptid)
{
    ADXF_PTINFO *ptinfo;
    s32 temp_s4;
    s32 var_a0_2;
    s32 var_s1;
    u32 nfile;
    s32 *top_rev1;
    u16 *top_rev0;
    Sint32 *fsizes_rev1;
    Uint16 *fsizes_rev0;
    Sint32 stat;

    top_rev0 = NULL;
    top_rev1 = NULL;
    fsizes_rev0 = NULL;
    fsizes_rev1 = NULL;

    /* Validate partition ID parameter */
    if (ptid != adxf_ldptnw_ptid) {
        ADXERR_CallErrFunc1("E0041303:illigal parameter 'ptid'.(ADXF_GetPtStat)");
        return ADXF_ERR_PRM;
    }

    /* Check current load status */
    stat = ADXF_GetStat(adxf_ldptnw_hn);
    if (stat != ADXF_STAT_READEND) {
        return stat;
    }

    /* Get partition info structure */
    ptinfo = adxf_ptinfo[ptid];

    /* Set up pointers based on partition table revision */
    if (ptinfo->rev == 1) {
        /* Revision 1: 32-bit file sizes */
        top_rev1 = &ptinfo->top;
        fsizes_rev1 = ptinfo->file_sizes;
    } else {
        /* Revision 0: 16-bit file sizes */
        fsizes_rev0 = ((ADXF_PTINFO_SMALL *)ptinfo)->file_sizes;
        top_rev0 = &((ADXF_PTINFO_SMALL *)ptinfo)->top;
    }

    var_s1 = 0;
    
    /* First-time processing: validate AFS header and extract file count */
    if (ptinfo->nfile == 0) {
        /* Validate AFS signature */
        if (memcmp(&adxf_ldpt_buf[var_s1], "AFS", sizeof("AFS")-1) != 0) {
            ADXERR_CallErrFunc1("E0040701:Illigal format(not AFS).(ADXF_GetPtStat)");
            adxf_CloseLdptnwHn();
            return ADXF_STAT_ERROR;
        }

        var_s1++;
        
        /* Validate file count (must not exceed 65536) */
        if (READ_BUF_INT32(var_s1) > 65536) {
            ADXERR_CallErrFunc1("E0040702:Illigal number of file.(ADXF_GetPtStat)");
            adxf_CloseLdptnwHn();
            return ADXF_STAT_ERROR;
        }

        /* Extract file count from AFS header */
        nfile = ptinfo->nfile = ptinfo->nentry = READ_BUF_INT32(var_s1);

        /* Calculate partition info structure size based on revision */
        if (ptinfo->rev == 1) {
            ptinfo->size = nfile * 4 + 0x120;
        } else {
            ptinfo->size = ((nfile * 2 + 0x11C) / 4) * 4;
        }

        var_s1++;

        /* Extract partition top sector address */
        if (ptinfo->rev == 1) {
            *top_rev1 = READ_BUF_INT32(var_s1) / 2048;
        } else {
            *top_rev0 = READ_BUF_INT32(var_s1) / 2048;
        }

        var_s1++;
    } else {
        var_s1++;
    }

    /* Process file size entries from partition table */
    temp_s4 = adxf_ldpt_rdsct * 512;

    for (;var_s1 < temp_s4; var_s1 += 2) {
        if (ptinfo->rev == 1) {
            /* Revision 1: store 32-bit file size in sectors */
            fsizes_rev1[adxf_flno++] = ADXF_CALC_BYTE2SCT(READ_BUF_INT32(var_s1));
        } else {
            /* Revision 0: store 16-bit file size in sectors */
            var_a0_2 = ADXF_CALC_BYTE2SCT(READ_BUF_INT32(var_s1));

            /* Validate that file size fits in 16 bits (< 128MB) */
            if (var_a0_2 & 0xFFFF0000) {
                ADXERR_CallErrFunc1("E2122501:AFS file has 128MB or more of inside file.(ADXF_GetPtStat)");
                adxf_CloseLdptnwHn();
                return ADXF_STAT_ERROR;
            }
            fsizes_rev0[adxf_flno++] = var_a0_2;
        }

        /* Check if all files have been processed */
        if (adxf_flno >= ptinfo->nfile) {
            stat = ADXF_STAT_READEND;
            adxf_CloseLdptnwHn();
            break;
        }
    }

    /* Check if more data needs to be read */
    if (var_s1 >= temp_s4) {
        /* Request next sector read or complete */
        if (ADXF_ReadNw(adxf_ldptnw_hn, adxf_ldpt_rdsct, adxf_ldpt_buf) < 0) {
            stat = ADXF_STAT_ERROR;
            adxf_CloseLdptnwHn();
        } else {
            stat = adxf_ldptnw_hn->stat;
        }
    }

    return stat;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
void ADXERR_CallErrFunc1(const Sint8 *msg);                        

// 100% matching!
Sint32 ADXF_GetStat(ADXF adxf)
{
    if (adxf == NULL)
    {
        ADXERR_CallErrFunc1("E9040832:'adxf' is NULL.(ADXF_GetStat)");
        
        return ADXF_ERR_PRM;
    }
    
    return adxf->stat;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 ADXF_GetStat(ADXF adxf) {
    if (adxf == NULL) {
        ADXERR_CallErrFunc1("E9040832:'adxf' is NULL.(ADXF_GetStat)");
        return ADXF_ERR_PRM;
    }

    return adxf->stat;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
static char* volatile adxf_build = "\nADXF Ver 6.07 Build:Mar 13 2001 11:41:26\n";
static Sint32 adxf_init_cnt = 0;
static ADX_FS adxf_obj[ADXF_OBJ_MAX] = { 0 };
static ADXF_PTINFO *adxf_ptinfo[ADXF_PART_MAX] = { 0 };
static Sint32 adxf_ocbi_fg = 0;
static ADXF_CMD_HSTRY adxf_cmd_hstry[ADXF_CMD_HSTRY_MAX] = { 0 };
static Uint16 adxf_cmd_ncall[ADXF_CMD_NUM_MAX] = { 0 };
static Sint32 adxf_hstry_no = 0;
static Sint32 adxf_flno = 0;
static ADXF adxf_ldptnw_hn = NULL;
static Sint32 adxf_ldptnw_ptid = 0;

// 100% matching!
void ADXF_Init(void) 
{
    adxf_build;
    
    if (adxf_init_cnt == 0)
    {
        memset(adxf_obj, 0, sizeof(adxf_obj));
        memset(adxf_ptinfo, 0, sizeof(adxf_ptinfo)); 
        memset(adxf_cmd_hstry, ADXF_CMD_HSTRY_MAX - 1, sizeof(adxf_cmd_hstry));
        memset(adxf_cmd_ncall, 0, sizeof(adxf_cmd_ncall));
        
        adxf_hstry_no = 0;
        
        adxf_ocbi_fg = 0;
        
        adxf_flno = 0;
        
        adxf_ldptnw_hn = NULL;
        adxf_ldptnw_ptid = -1; 
    }
    
    adxf_init_cnt++;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
extern Char8* volatile adxf_build;
extern s32 adxf_flno;
extern s32 adxf_init_cnt;

void ADXF_Init() {
    adxf_build;

    if (adxf_init_cnt == 0) {
        memset(adxf_obj, 0, sizeof(adxf_obj));
        memset(adxf_ptinfo, 0, sizeof(adxf_ptinfo));
        memset(adxf_cmd_hstry, 0xFF, sizeof(adxf_cmd_hstry));
        memset(adxf_cmd_ncall, 0, sizeof(adxf_cmd_ncall));
        adxf_hstry_no = 0;
        adxf_ocbi_fg = 0;
        adxf_flno = 0;
        adxf_ldptnw_hn = NULL;
        adxf_ldptnw_ptid = -1;
    }

    adxf_init_cnt += 1;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
void ADXERR_CallErrFunc1(const Sint8 *msg);             
void ADXF_Close(ADXF adxf);                    
ADXF ADXF_Open(Char8 *fname, void *atr);                           
Sint32 adxf_ChkPrmPt(Sint32 ptid, void *ptinfo);                       
Sint32 adxf_LoadData(ADXF adxf, Sint32 nsct, void *rdbuf);    
ADXF_PTINFO *adxf_ptinfo[ADXF_PART_MAX];
static Sint32 work[2112];
static Sint32 *buf;
static Sint8 *wrk32;

// 100% matching!
Sint32 ADXF_LoadPartition(Sint32 ptid, Char8 *fname, void *ptinfo, Sint32 nfile)
{
    Sint32 ret;
	Sint32 flno;
	Sint32 pos;
	Sint32 rderr;
	Uint16 *infotbl;
	ADXF adxf;
    Uint16 *ftbl;
    ADXF_PTINFO* info;
    
    ret = adxf_ChkPrmPt(ptid, ptinfo);
    
    if (ret < ADXF_ERR_OK) 
    {
        return ret;
    }
    
    info = ptinfo;
    
    adxf = ADXF_Open(fname, NULL);
    
    if (adxf == NULL) 
    {
        ADXERR_CallErrFunc1((const Sint8*)"E9040804:can't open file.(ADXF_LoadPartition)");
        
        return ADXF_ERR_FATAL;
    }
    
    memset(info, 0, sizeof(ADXF_PTINFO));
    
    info->next = NULL;

    adxf_ptinfo[ptid] = info;

    ret = ADXF_ERR_FATAL;
    
    infotbl = (Uint16*)&info->top;
    
    strncpy((char*)&info->fname, fname, ADXF_FNAME_MAX);
    
    info->type = 0;

    buf = (Sint32*)(((Uint32)work + ADXF_DEF_DMA_ALIGN) & ~0x3F); 
    
    wrk32 = (Sint8*)(((Uint32)work + ADXF_DEF_DMA_ALIGN) & ~0x3F);
    
    ftbl = (Uint16*)&info->top + 1;

    flno = 0;

    info->nfile = 0;
    
    for (rderr = 0; rderr < 3; )
    {
        if (adxf_LoadData(adxf, 1, buf) > 0)
        {
            pos = 0;
            
            if (info->nfile == 0)
            {
                pos++;
                
                if (buf[1] > ADXF_FILE_MAX)
                {
                    buf[1] = ADXF_FILE_MAX;
                    
                    ret = ADXF_ERR_AFS_FILE; 
                    goto label;
                } 
                else 
                {
                    info->nfile = info->nentry = (nfile >= buf[1]) ? buf[1] : nfile;
                    
                    info->size = (((Uint32)info->nfile + 140) / 2) * 4;

                    pos++;
                    
                    *infotbl = buf[pos] / ADXF_DEF_SCT_SIZE; 
                    
                    pos++;
                }
            }
            else
            {
                pos++;
            } 

            for ( ; pos < ADXF_DEF_REQ_RD_SCT; pos += 2)
            {
                ftbl[flno++] = (buf[pos] + (ADXF_DEF_SCT_SIZE - 1)) / ADXF_DEF_SCT_SIZE;
                
                if (flno >= info->nfile) 
                {
                    ret = ADXF_ERR_OK;
                    goto label;
                }
            }
            
            rderr = 0;
        } 
        else 
        {
            rderr++;
        }
    }
    
    if (rderr == 3) 
    {
        ADXERR_CallErrFunc1((const Sint8*)"E9040805:read error.(ADXF_LoadPartition)");
    }
    
label:
    if (ret == ADXF_ERR_AFS_FILE)
    {
        ADXERR_CallErrFunc1((const Sint8*)"E9040806:file is broken.(ADXF_LoadPartition)");
    }
    
    ADXF_Close(adxf);
    
    return ret;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
char *strncpy(char *, char *, int);
void ADXERR_CallErrFunc1(const Sint8 *msg);                      
void ADXF_Close(ADXF adxf);                               
ADXF ADXF_Open(Char8 *fname, void *atr);                       
Sint32 ADXF_ReadNw32(ADXF adxf, Sint32 nsct, void *buf);                    
Sint32 adxf_ChkPrmPt(Sint32 ptid, void *ptinfo);     
Sint32 adxf_flno;
ADXF adxf_ldptnw_hn;
Sint32 adxf_ldptnw_ptid;
ADXF_PTINFO *adxf_ptinfo[ADXF_PART_MAX];
static Sint32 work[2112];
static Sint8 *wrk32;
static Sint32 *buf;

// 100% matching!
Sint32 ADXF_LoadPartitionNw(Sint32 ptid, Char8 *fname, void *dir, void *ptinfo) 
{
    Sint32 rqsct;
    Sint32 ret;

    ret = adxf_ChkPrmPt(ptid, ptinfo);
    
    if (ret >= ADXF_ERR_OK) 
    {
        if (adxf_ldptnw_ptid >= 0) 
        {
            ADXERR_CallErrFunc1((const Sint8*)"E0042401:multi-load partition.(ADXF_LoadPartitionNw)");
            
            return ADXF_ERR_FATAL;
        }
        
        adxf_ldptnw_hn = ADXF_Open(fname, dir);
        
        if (adxf_ldptnw_hn == NULL) 
        {
            ADXERR_CallErrFunc1((const Sint8*)"E9040804:can't open file.(ADXF_LoaddPartitionNw)");
            
            return ADXF_ERR_FATAL;
        }
        
        adxf_ldptnw_ptid = ptid;
        
        adxf_flno = 0;
        
        memset(ptinfo, 0, sizeof(ADXF_PTINFO));
        
        ((ADXF_PTINFO*)ptinfo)->next = NULL;
        
        adxf_ptinfo[ptid] = ptinfo;
        
        strncpy((char*)&((ADXF_PTINFO*)ptinfo)->fname, fname, ADXF_FNAME_MAX);
        
        ((ADXF_PTINFO*)ptinfo)->type = 0;
        
        ((ADXF_PTINFO*)ptinfo)->curdir = dir;
        
        wrk32 = (Sint8*)((Uint32)work & ADXF_DEF_ALIGN_CALC);

        buf = (Sint32*)((Uint32)work & ADXF_DEF_ALIGN_CALC);
        
        rqsct = ADXF_ReadNw32(adxf_ldptnw_hn, 1, buf);
        
        if (rqsct >= 0) 
        {
            ((ADXF_PTINFO*)ptinfo)->nfile = 0;
            
            ret = ADXF_ERR_OK;
        }
        else 
        {
            ADXF_Close(adxf_ldptnw_hn);
            
            return rqsct;
        }
    }
    
    return ret;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
extern void* adxf_ldpt_work;

Sint32 ADXF_LoadPartitionNw(Sint32 ptid, Char8* fname, void* dir, void* ptinfo) {
    void* tmpbuf = (void*)(((Uint32)&adxf_ldpt_work + 0x40) & ~0x3F);
    return ADXF_LoadPtNwEx(ptid, fname, dir, ptinfo, tmpbuf, 0x800);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
extern void InvalidDCache(void *, void *);                      

void ADXF_Ocbi(Sint8* buf, long bsize)
{
    InvalidDCache(buf, buf + bsize - 1);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
extern void InvalidDCache(void *, void *);                      

// 100% matching!
void ADXF_Ocbi(void *address, Uint64 size)
{
    Sint8* temp; // TODO: this variable is not really needed, MWCC doesn't like arithmetic with void pointers, so remove this when GCC is finally added

    temp = address;
    
    InvalidDCache(temp, (temp + size) - 1);
}

// cc: ee-gcc2.96 -O2 -G0 -g2
//s32 InvalidDCache(s8*);                             /* extern */

s32 ADXF_Ocbi(s8* buf, s32 bsize) {
    InvalidDCache(buf, &buf[bsize - 1]);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
void ADXCRS_Lock(void);                              
void ADXCRS_Unlock(void);                                  
void ADXF_Close(ADXF adxf);                             
ADXF adxf_CreateAdxFs(void);                         
void adxf_SetCmdHstry(Sint32 cmdid, Sint32 fg, Sint32 prm0, Sint32 prm1, Sint32 prm2);                
Sint32 adxf_SetFileInfoEx(ADXF adxf, Sint8 *fname, void *atr);             

// 100% matching!
ADXF ADXF_Open(Char8 *fname, void *atr)
{
    ADXF adxf;

    adxf_SetCmdHstry(1, 0, (Sint32)fname, (Sint32)atr, -1);
    
    ADXCRS_Lock();
    
    adxf = adxf_CreateAdxFs();
    
    if ((adxf != NULL) && (adxf_SetFileInfoEx(adxf, (Sint8*)fname, atr) < 0)) 
    {
        ADXF_Close(adxf);
        
        adxf = NULL;
    }
    
    ADXCRS_Unlock();
    
    adxf_SetCmdHstry(1, 1, (Sint32)fname, (Sint32)atr, -1);
    
    return adxf;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 adxf_SetFileInfoEx(ADX_FS*, s8*, void*);

ADXF ADXF_Open(Char8* fname, void* atr) {
    ADXF adxf;

    adxf_SetCmdHstry(ADXF_CMD_OPEN, 0, (Sint32) fname, (Sint32) atr, -1);
    adxf = adxf_CreateAdxFs();
    
    if (adxf != NULL) {
        if (adxf_SetFileInfoEx(adxf, fname, atr) < 0) {
            ADXF_Close(adxf);
            adxf = NULL;
        }
    }

    adxf_SetCmdHstry(ADXF_CMD_OPEN, 1, (Sint32) fname, (Sint32) atr, -1);
    return adxf;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
void ADXCRS_Lock(void);                              
void ADXCRS_Unlock(void);                                  
void ADXF_Close(ADXF adxf);                             
ADXF adxf_CreateAdxFs(void);                          
Sint32 adxf_SetAfsFileInfo(ADXF adxf, Sint32 ptid, Sint32 flid);             
void adxf_SetCmdHstry(Sint32 cmdid, Sint32 fg, Sint32 prm0, Sint32 prm1, Sint32 prm2);                

// 100% matching!
ADXF ADXF_OpenAfs(Sint32 ptid, Sint32 flid)
{
    ADXF adxf;

    adxf_SetCmdHstry(2, 0, ptid, flid, -1);
    
    ADXCRS_Lock();
    
    adxf = adxf_CreateAdxFs();
    
    if ((adxf != NULL) && (adxf_SetAfsFileInfo(adxf, ptid, flid) < 0)) 
    {
        ADXF_Close(adxf);
        
        adxf = NULL;
    }
    
    ADXCRS_Unlock();
    
    adxf_SetCmdHstry(2, 1, ptid, flid, -1);
    
    return adxf;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
extern void ADXF_Close(ADXF adxf);                             
extern ADXF adxf_CreateAdxFs();                         
extern s32 adxf_SetAfsFileInfo(ADXF adxf, s32 ptid, s32 flid);             
extern void adxf_SetCmdHstry(s32 ncall, s32 fg, s32 ptid, s32 flid, s32 type);             

ADXF ADXF_OpenAfs(s32 ptid, s32 flid) {
    ADXF adxf;

    adxf_SetCmdHstry(2, 0, ptid, flid, -1);
    
    adxf = adxf_CreateAdxFs();
    
    if ((adxf != NULL) && (adxf_SetAfsFileInfo(adxf, ptid, flid) < 0)) {
        ADXF_Close(adxf);
        
        adxf = NULL;
    }
    
    adxf_SetCmdHstry(2, 1, ptid, flid, -1);
    
    return adxf;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
/*    スレッドパラメータ構造体        */
/*    Parameter structure of Thread Param    */
typedef struct {
    int    prio_lock;        // Lock Thread priority
    int    prio_safe;        // Safe Thread priority
    int    prio_vsync;        // Vsync Thread priority
    int    prio_main;        // Main Thread Normary priority
    int    prio_mwidle;    // Middleware Idle Thread priority
} ADXM_TPRM;

/*    スレッドパラメータ構造体(拡張版)                */
/*    Parameter structure of Extended Thread Param    */
typedef struct {
    int    prio_lock;        // Lock Thread priority
    int    prio_safe;        // Safe Thread priority
    int    prio_usrvsync;    // User Vsync Thread priority
    int    prio_vsync;        // Vsync Thread priority
    int    prio_main;        // Main Thread Normary priority
    int    prio_mwidle;    // Middleware Idle Thread priority
    int    prio_usridle;    // User Idle Thread priority
} ADXM_TPRM_EX;

typedef struct UNKNOWN1 
{
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
} UNKNOWN1;

extern void ADXCRS_Lock(void);                                  
extern void ADXCRS_Unlock(void);                               
extern void ADXERR_CallErrFunc1(Char8* msg);                
extern void ADXF_Ocbi(Sint8* buf, Sint64 bsize);                         
extern SJ SJRBF_Create(Sint8 *buf, Sint32 bsize, Sint32 xsize);           
extern void adxf_SetCmdHstry(Sint32 ncall, Sint32 fg, Sint32 ptid, Sint32 flid, Sint32 type);              
extern Sint32 adxf_read_sj32(ADXF adxf, Sint32 nsct, SJ sj);      
extern ADXM_TPRM_EX adxf_chkp_tcnt;
extern int adxf_ocbi_fg;
extern UNKNOWN1 adxf_tcnt;

#define REG_RCNT0_COUNT     (volatile int *)0x10000000

#define getRcnt0CountShort() *REG_RCNT0_COUNT & 0xFFFF

Sint32 ADXF_ReadNw32(ADXF adxf, Sint32 nsct, void *buf)
{
    int temp_v0_2;
    SJ temp_v0;

    adxf_tcnt.unk0 = getRcnt0CountShort();
    adxf_SetCmdHstry(4, 0, adxf, nsct, buf);
    adxf_tcnt.unk4 = getRcnt0CountShort();
    adxf_chkp_tcnt.prio_lock = getRcnt0CountShort();
    
    if (adxf == NULL) {
        ADXERR_CallErrFunc1("E9040816:'adxf' is NULL.(ADXF_ReadNw32)");
        return -3;
    }
    
    adxf_chkp_tcnt.prio_safe = getRcnt0CountShort();
    
    if (nsct < 0)  {
        ADXERR_CallErrFunc1("E9040817:'nsct' is negative.(ADXF_ReadNw32)"); 
        return -3;
    }
    
    adxf_chkp_tcnt.prio_usrvsync = getRcnt0CountShort();
    
    if (buf == 0)  {
        ADXERR_CallErrFunc1("E9040818:'buf' is NULL.(ADXF_ReadNw32)");
        return -3;
    }
    
    adxf_chkp_tcnt.prio_vsync = getRcnt0CountShort();
    adxf_chkp_tcnt.prio_main = getRcnt0CountShort();
    
    if (adxf->stat != 2)  {
        adxf_chkp_tcnt.prio_mwidle = getRcnt0CountShort(); 
        if (adxf->sj != NULL)  {
            ADXERR_CallErrFunc1("E9040821:'sj' is NULL.(ADXF_ReadNw32)"); 
            return -1;
        }
        
        adxf_chkp_tcnt.prio_usridle = getRcnt0CountShort();
        adxf_tcnt.unk8 = getRcnt0CountShort();
        temp_v0 = SJRBF_Create(buf, nsct << 0xB, 0);
        
        if (temp_v0 == NULL) {
            return -2;
        } else {
            adxf->bsize = nsct << 0xB;
            adxf->buf = buf; 
            adxf_tcnt.unkC = getRcnt0CountShort();
            
            ADXCRS_Lock();
            
            adxf_tcnt.unk10 = getRcnt0CountShort();
            if (adxf_ocbi_fg == 1) {
                ADXF_Ocbi(adxf->buf, adxf->bsize);
            }
            
            adxf_tcnt.unk14 = getRcnt0CountShort();
            temp_v0_2 = adxf_read_sj32(adxf, nsct, temp_v0);
            
            if (temp_v0_2 <= 0)  {
                temp_v0->vtbl->Destroy(temp_v0);
            } else {
                adxf->sj = temp_v0;
            }
            
            adxf_tcnt.unk18 = getRcnt0CountShort();  
            adxf->sjflag = 0;
            ADXCRS_Unlock(); 
            adxf_SetCmdHstry(4, 1, adxf, nsct, buf); 
            adxf_tcnt.unk1C = getRcnt0CountShort();
            return temp_v0_2;
        }
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXCRS_Lock();                                    /* extern */
void ADXCRS_Unlock();                                  /* extern */
Sint32 adxf_read_sj32(Sint32, Sint32, SJ_OBJ*);              /* extern */

Sint32 ADXF_ReadNw32(ADXF adxf, Sint32 nsct, void* buf) {
    SJ sj;
    SJ sjrbf;
    Sint32 bsize;
    Sint32 temp_v0_2;

    adxf_SetCmdHstry(4, 0, adxf, nsct, buf);

    if (adxf == 0) {
        ADXERR_CallErrFunc1("E9040816:'adxf' is NULL.(ADXF_ReadNw32)");
        return ADXF_ERR_PRM;
    }

    if (nsct < 0) {
        ADXERR_CallErrFunc1("E9040817:'nsct' is negative.(ADXF_ReadNw32)");
        return ADXF_ERR_PRM;
    }

    if (buf == NULL) {
        ADXERR_CallErrFunc1("E9040818:'buf' is NULL.(ADXF_ReadNw32)");
        return ADXF_ERR_PRM;
    }

    if (adxf->stat == ADXF_STAT_READING) {
        return ADXF_ERR_OK;
    }

    if (adxf->sj != NULL) {
        ADXERR_CallErrFunc1("E9040821:'sj' must be NULL.(ADXF_ReadNw32)");
        return ADXF_ERR_FATAL;
    }

    bsize = nsct << 11;
    sjrbf = SJRBF_Create(buf, bsize, 0);

    if (sjrbf == NULL) {
        return ADXF_ERR_INTERNAL;
    }
    
    ADXCRS_Lock();
    adxf->buf = buf;
    adxf->sj = sjrbf;
    adxf->bsize = bsize;

    if (adxf_ocbi_fg == 1) {
        ADXF_Ocbi(buf, bsize);
    }

    ADXCRS_Unlock();
    temp_v0_2 = adxf_read_sj32(adxf, nsct, adxf->sj);

    if (temp_v0_2 <= 0) {
        ADXCRS_Lock();
        sj = adxf->sj;
        
        if (sj != NULL) {
            SJ_Destroy(sj);
            adxf->sj = NULL;
        }

        ADXCRS_Unlock();
    }

    adxf->sjflag = 0;
    adxf_SetCmdHstry(4, 1, adxf, nsct, buf);
    return temp_v0_2;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
extern void ADXERR_CallErrFunc1(Char8* err_msg);                          
extern Sint32 ADXF_Stop(ADXF adxf);                     
extern void ADXSTM_SetOfst(ADXSTM, int);              
extern void adxf_SetCmdHstry(Sint32 ncall, Sint32 fg, Sint32 ptid, Sint32 flid, Sint32 arg4);           

Sint32 ADXF_Seek(ADXF adxf, Sint32 pos, Sint32 type) {
    adxf_SetCmdHstry(6, 0, (Sint32)adxf, pos, type);

    if (adxf == NULL) {
        ADXERR_CallErrFunc1("E9040825:'adxf' is NULL.(ADXF_Seek)");
        return -3;
    }

    if (adxf->stat == 2) {
        ADXF_Stop(adxf);
    }

    if (type == 0) {
        adxf->skpos = pos;
    } else if (type == 1) {
        adxf->skpos += pos;
    } else if (type == 2) {
        adxf->skpos = adxf->fnsct + pos;
    } else {
        ADXERR_CallErrFunc1("E9040826:'type' is illigal.(ADXF_Seek)");
        return -3;
    }

    if (adxf->skpos < 0) {
        adxf->skpos = 0;
    } else if (adxf->fnsct < adxf->skpos) {
        adxf->skpos = adxf->fnsct;
    }

    ADXSTM_SetOfst(adxf->stm, adxf->ofst + adxf->skpos);
    adxf_SetCmdHstry(6, 1, (Sint32)adxf, pos, type);
    return adxf->skpos;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
void ADXERR_CallErrFunc1(const Sint8 *msg);                          
Sint32 ADXF_Stop(ADXF adxf);                     
void ADXSTM_SetOfst(ADXSTM stm, Sint32 ofst);              
void adxf_SetCmdHstry(Sint32 cmdid, Sint32 fg, Sint32 prm0, Sint32 prm1, Sint32 prm2);          

// 100% matching!
Sint32 ADXF_Seek(ADXF adxf, Sint32 pos, Sint32 type)
{
    adxf_SetCmdHstry(6, 0, (Sint32)adxf, pos, type);

    if (adxf == NULL) 
    {
        ADXERR_CallErrFunc1((const Sint8*)"E9040825:'adxf' is NULL.(ADXF_Seek)");
        
        return ADXF_ERR_PRM;
    }

    if (adxf->stat == ADXF_STAT_READING)
    {
        ADXF_Stop(adxf);
    }

    if (type == 0) 
    {
        adxf->skpos = pos;
    } 
    else if (type == 1) 
    {
        adxf->skpos += pos;
    } 
    else if (type == 2) 
    {
        adxf->skpos = adxf->fnsct + pos;
    } 
    else
    {
        ADXERR_CallErrFunc1((const Sint8*)"E9040826:'type' is illigal.(ADXF_Seek)");
        
        return ADXF_ERR_PRM;
    }

    if (adxf->skpos < 0)
    {
        adxf->skpos = 0;
    }
    else if (adxf->fnsct < adxf->skpos)
    {
        adxf->skpos = adxf->fnsct;
    }

    ADXSTM_SetOfst(adxf->stm, adxf->ofst + adxf->skpos);
    
    adxf_SetCmdHstry(6, 1, (Sint32)adxf, pos, type);
    
    return adxf->skpos;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
Sint32 adxf_ocbi_fg;

// 100% matching!
void ADXF_SetOcbiSw(Sint32 sw) 
{
    adxf_ocbi_fg = sw;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
extern void ADXCRS_Lock(void);                         
extern void ADXCRS_Unlock(void);                             
extern void ADXERR_CallErrFunc1(Char8* err_msg);                        
extern int ADXSTM_GetCurOfst(int, void*);                 
extern void ADXSTM_Stop(int);                           
extern void adxf_CloseSjStm(void*);                           
extern void adxf_SetCmdHstry(Sint32 arg0, Sint32 arg1, Sint32 ptid, Sint32 flid, Sint32 arg4);              

Sint32 ADXF_Stop(ADXF adxf)
{
    Sint32 sp0;
    
    adxf_SetCmdHstry(5, 0, adxf, -1, -1);
    
    if (adxf == NULL)
    {
        ADXERR_CallErrFunc1("E9040822:'adxf' is NULL.(ADXF_Stop)");
        return -3;
    } 
    else 
    {
        switch (adxf->stat) 
        {                         
        case 3:
            adxf->stat = 1;
        case 1:
            return adxf->skpos;
        default:
            if (adxf->stm == 0) 
            {
                ADXERR_CallErrFunc1("E9040823:'adxf->stm' is NULL.(ADXF_Stop)");
                return -1;
            }
            ADXCRS_Lock();
            ADXSTM_Stop(adxf->stm);
            ADXSTM_GetCurOfst(adxf->stm, &sp0);
            adxf->rdsct = sp0;
            adxf_CloseSjStm(adxf);
            adxf->stat = 1;
            ADXCRS_Unlock();
            adxf_SetCmdHstry(5, 1, adxf, -1, -1);
            return adxf->skpos;
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 ADXF_Stop(ADXF adxf) {
    ADXSTM stm;

    adxf_SetCmdHstry(5, 0, adxf, -1, -1);
    
    if (adxf == NULL) {
        ADXERR_CallErrFunc1("E9040822:'adxf' is NULL.(ADXF_Stop)");
        return ADXF_ERR_PRM;
    }

    switch (adxf->stat) {
    case 3:
        adxf->stat = 1;
        /* fallthrough */

    case 1:
        break;

    default:
        stm = adxf->stm;

        if (stm == NULL) {
            ADXERR_CallErrFunc1("E9040823:'adxf->stm' is NULL.(ADXF_Stop)");
            return -1;
        }

        ADXSTM_Stop(stm);
        ADXCRS_Lock();
        adxf->rdsct = ADXSTM_Tell(adxf->stm) - adxf->skpos;
        adxf_CloseSjStm(adxf);
        adxf->stat = 1;
        ADXCRS_Unlock();
        adxf_SetCmdHstry(5, 1, adxf, -1, -1);
        break;
    }

    return adxf->skpos;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void ADXSTM_StopNw(ADXSTM_OBJ*);

Sint32 ADXF_StopNw(ADXF adxf) {
    adxf_SetCmdHstry(ADXF_CMD_STOP_NW, 0, (Sint32) adxf, -1, -1);

    if (adxf == NULL) {
        ADXERR_CallErrFunc1("E2092301:'adxf' is NULL.(ADXF_StopNw)");
        return ADXF_ERR_PRM;
    }

    switch (adxf->stat) {
    case 1:
        // Do nothing
        break;

    case 3:
        adxf->stat = 1;
        break;

    default:
        if (adxf->stm == NULL) {
            ADXERR_CallErrFunc1("E2092302:'adxf->stm' is NULL.(ADXF_StopNw)");
            return ADXF_ERR_FATAL;
        }

        ADXSTM_StopNw(adxf->stm);
        adxf->stopnw_flg = 1;
        adxf_SetCmdHstry(ADXF_CMD_STOP_NW, 1, (Sint32) adxf, -1, -1);
        break;
    }

    return adxf->skpos;
}
