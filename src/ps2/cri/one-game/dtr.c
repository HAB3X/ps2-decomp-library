/* dtr: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// EE
void SyncDCache(void *, void *);                         
int sceSifDmaStat(unsigned int id);                         
unsigned int sceSifSetDma(sceSifDmaData *sdd, int len);  
// CRI
void SJ_SplitChunk(SJCK *ck, Sint32 nbyte, SJCK *ck1, SJCK *ck2);          

// 100% matching!
void DTR_ExecHndl(DTR dtr)
{
    SJCK cks;
	SJCK cks2;
	SJCK ckd;
	SJCK ckd2;
	Sint32 len;
    Uint8 temp;

    if (dtr->stat == DTR_STAT_EXEC) 
    {
        temp = dtr->trnflg;

        if (dtr->trnflg == dtr->stat) 
        {
            if (sceSifDmaStat(dtr->dma_id) < 0)
            {
                SJ_PutChunk(dtr->sjsrc, 0, &dtr->cks);
                
                dtr->cks.data = NULL;
                
                dtr->cks.len = 0;
                
                SJ_PutChunk(dtr->sjdst, 1, &dtr->ckd);
                
                dtr->ckd.data = NULL;
                
                dtr->ckd.len = 0;
                
                dtr->trnflg = DTR_DTXFNO_CREATE;
                
                dtr->total_tbyte += dtr->cks.len;
    
                if (dtr->cks.len != 0) 
                {
                    printf("DTR_ExecHndl: Internal Error\n");
    
                    while (TRUE);
                }
    
                temp = DTR_DTXFNO_CREATE;
            } 
            else 
            {
                temp = dtr->trnflg;
            }
        }
    
        if (temp == DTR_DTXFNO_CREATE) 
        {
            SJ_GetChunk(dtr->sjsrc, 1, SJCK_LEN_MAX, &cks);
            SJ_GetChunk(dtr->sjdst, 0, SJCK_LEN_MAX, &ckd);
            
            len = MIN(cks.len, ckd.len);
            len = (len / dtr->blklen) * dtr->blklen;
            
            SJ_SplitChunk(&cks, len, &cks, &cks2);
            
            SJ_UngetChunk(dtr->sjsrc, 1, &cks2);
            
            SJ_SplitChunk(&ckd, len, &ckd, &ckd2);
            
            SJ_UngetChunk(dtr->sjdst, 0, &ckd2);
        
            if (len > 0) 
            {
                if ((cks.len & 0x3F))
                {
                    printf("DTR_ExecHndl: Internal Error len\n");
                    printf("cks.data=%08x, ckd.data=%08x, cks.len=%d\n", cks.data, ckd.data, cks.len);
            
                    while (TRUE);
                }
            
                if (((Sint32)cks.data & 0x3F)) 
                {
                    printf("DTR_ExecHndl: Internal Error cks.data\n");
                    printf("cks.data=%08x, ckd.data=%08x, cks.len=%d\n", cks.data, ckd.data, cks.len);
            
                    while (TRUE);
                }
                
                if (((Sint32)ckd.data & 0x3F)) 
                {
                    printf("DTR_ExecHndl: Internal Error ckd.data\n");
                    printf("cks.data=%08x, ckd.data=%08x, cks.len=%d\n", cks.data, ckd.data, cks.len);
            
                    while (TRUE);
                }
            
                SyncDCache(cks.data, cks.data + (cks.len - 1));
                
                dtr->dma.data = (Sint32)cks.data & 0xFFFFFFF;
                
                dtr->dma.addr = (Sint32)ckd.data;
                
                dtr->dma.size = cks.len;
                
                dtr->dma.mode = 0;
                
                dtr->dma_id = sceSifSetDma(&dtr->dma, 1);
            
                if (dtr->dma_id == 0) 
                {
                    printf("E0101701 DTR_ExecHndl: can't use DMA\n");
                    
                    SJ_UngetChunk(dtr->sjsrc, 1, &cks);
                    SJ_UngetChunk(dtr->sjdst, 0, &ckd);
                } 
                else 
                {
                    dtr->cks = cks;
                    dtr->ckd = ckd;
                    
                    dtr->trnflg = DTR_DTXFNO_DESTROY;
                }
            }
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
#define MIN(a, b) ((a) < (b) ? (a) : (b))

void DTR_ExecHndl(DTR dtr) {
    SJCK cks;
    SJCK sp10;
    SJCK ckd;
    SJCK sp30;
    Sint32 nbyte;
    Uint8 var_v1;

    if (dtr->unk1 != 1) {
        return;
    }

    var_v1 = dtr->unk2;

    if (dtr->unk2 == dtr->unk1) {
        if (sceSifDmaStat(dtr->unk2C) < 0) {
            SJ_PutChunk(dtr->unk4, 0, &dtr->unkC);
            dtr->unkC.data = NULL;
            dtr->unkC.len = 0;
            SJ_PutChunk(dtr->unk8, 1, &dtr->unk14);
            dtr->unk14.data = NULL;
            dtr->unk14.len = 0;
            dtr->unk2 = 0;
            dtr->unk3C += dtr->unkC.len;

            if (dtr->unkC.len != 0) {
                scePrintf("DTR_ExecHndl: Internal Error\n");

                while (1) {
                    // Do nothing
                }
            }

            var_v1 = 0;
        } else {
            var_v1 = dtr->unk2;
        }
    }

    if (var_v1 != 0) {
        return;
    }

    SJ_GetChunk(dtr->unk4, 1, SJCK_LEN_MAX, &cks);
    SJ_GetChunk(dtr->unk8, 0, SJCK_LEN_MAX, &ckd);
    nbyte = MIN(cks.len, ckd.len);
    nbyte = nbyte / dtr->unk38 * dtr->unk38;
    SJ_SplitChunk(&cks, nbyte, &cks, &sp10);
    SJ_UngetChunk(dtr->unk4, 1, &sp10);
    SJ_SplitChunk(&ckd, nbyte, &ckd, &sp30);
    SJ_UngetChunk(dtr->unk8, 0, &sp30);

    if (nbyte <= 0) {
        return;
    }

    if (cks.len & 0x3F) {
        scePrintf("DTR_ExecHndl: Internal Error len\n");
        scePrintf("cks.data=%08x, ckd.data=%08x, cks.len=%d\n", cks.data, ckd.data, cks.len);

        while (1) {
            // Do nothing
        }
    }

    if ((u32)cks.data & 0x3F) {
        scePrintf("DTR_ExecHndl: Internal Error cks.data\n");
        scePrintf("cks.data=%08x, ckd.data=%08x, cks.len=%d\n", cks.data, ckd.data, cks.len);

        while (1) {
            // Do nothing
        }
    }
    

    if ((u32)ckd.data & 0x3F) {
        scePrintf("DTR_ExecHndl: Internal Error ckd.data\n");
        scePrintf("cks.data=%08x, ckd.data=%08x, cks.len=%d\n", cks.data, ckd.data, cks.len);

        while (1) {
            // Do nothing
        }
    }

    SyncDCache(cks.data, cks.data + cks.len - 1);
    dtr->dma_data.data = (u32) cks.data & 0x0FFFFFFF;
    dtr->dma_data.addr = (u32) ckd.data;
    dtr->dma_data.size = cks.len;
    dtr->dma_data.mode = 0;
    dtr->unk2C = sceSifSetDma(&dtr->dma_data, 1);

    if (dtr->unk2C == 0) {
        scePrintf("E0101701 DTR_ExecHndl: can't use DMA\n");
        SJ_UngetChunk(dtr->unk4, 1, &cks);
        SJ_UngetChunk(dtr->unk8, 0, &ckd);
    } else {
        dtr->unkC = cks;
        dtr->unk14 = ckd;
        dtr->unk2 = 1;
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
void DTR_ExecHndl(DTR dtr);                        
void DTX_ExecServer(void);                      
DTR_OBJ dtr_obj[16]; 

// 100% matching!
void DTR_ExecServer(void) 
{
    Sint32 i;
    DTR dtr;

    for (i = 0; i < 16; i++)
    {
        dtr = &dtr_obj[i];
        
        if (dtr->used == TRUE) 
        {
            DTR_ExecHndl(dtr);
        } 
    }

    DTX_ExecServer();
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void DTR_ExecServer() {
    Sint32 i;

    for (i = 0; i < DTR_MAX_OBJ; i++) {
        if (dtr_obj[i].unk0 == 1) {
            DTR_ExecHndl(&dtr_obj[i]);
        }
    }

    DTX_ExecServer();
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
Sint32 dtr_init_cnt;

// 100% matching!
void DTR_Finish(void) 
{
    dtr_init_cnt--;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
// 100% matching!
void DTR_Start(DTR dtr) 
{
    dtr->total_tbyte = 0;
    
    dtr->stat = DTR_STAT_EXEC;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void DTR_Start(DTR dtr) {
    dtr->unk3C = 0;
    dtr->unk1 = 1;
}
