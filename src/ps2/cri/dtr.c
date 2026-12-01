/* dtr: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void DTR_Init(void)
{
    ADXMSG_PrintErr("DTR_Init: in (%d)\n", dtr_init_cnt);
    if (dtr_init_cnt == 0) {
        memset(dtr_obj, 0, sizeof(dtr_obj));
    }
    dtr_init_cnt++;
    ADXMSG_PrintErr("DTR_Init: out\n");
}

// cc: ee-gcc2.96 -O2 -G0
DtrObj *DTR_Create(SfdSj *sjs, SfdSj *sjd)
{
    DtrObj *dtr;
    int i;
    SJCRS_Lock();
    for (i = 0; i < 32; i++) {
        dtr = &dtr_obj[i];
        if (dtr->used == 0) {
            break;
        }
    }
    if (i == 32) {
        ADXMSG_PrintErr("i:%d DTR_MAX_OBJ:%d\n", 32, 32);
        dtr = 0;
    } else {
        memset(dtr, 0, sizeof(DtrObj));
        /* matching construct: statement-order sweep — the int store of 1 before the byte store */
        dtr->stat = 0;
        dtr->unit = 64;
        dtr->sjs = sjs;
        dtr->sjd = sjd;
        dtr->transfer = 0;
        dtr->srclin = 1;
        dtr->used = 1;
        dtr->dstlin = 0;
    }
    SJCRS_Unlock();
    return dtr;
}

// cc: ee-gcc2.96 -O2 -G0
void DTR_Destroy(int a0) {
    Forward33B658_3389F8();
    *(char *)a0 = 0;
    Forward33B670_338A10();
}

// cc: ee-gcc2.96 -O2 -G0
void DTR_Stop(DTR dtr)
{
    dtr->stat = 0;
    if (dtr->trnflg == 1) {
        while (SifDmaStat(dtr->dma_id) >= 0) {
        }
        dtr->sjsrc->vtbl->PutChunk(dtr->sjsrc, 0, &dtr->cks);
        dtr->cks.data = 0;
        dtr->cks.len = 0;
        dtr->sjdst->vtbl->PutChunk(dtr->sjdst, 1, &dtr->ckd);
        dtr->ckd.data = 0;
        dtr->trnflg = 0;
        dtr->ckd.len = 0;
        dtr->total_tbyte += dtr->cks.len;
    }
}
