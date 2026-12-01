/* adxps2: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
int ADXPS2_ExecVint(int arg) {
    adxt_vsync_cnt += 1;
    if (adxps2_exec_vint == 0) {
        adxps2_exec_vint = 1;
        if (adxm_setup_count > 0) {
            if (adxm_vsync_busy != 1) {
                adxm_iWakeupThread(adxm_vsync_thid);
            }
            if (adxm_fs_busy != 1) {
                adxm_iWakeupThread(adxm_fs_thid);
            }
            if (adxm_IsSetupThrdEx() == 1 && adxm_usrvsync_busy != 1) {
                adxm_iWakeupThread(adxm_usrvsync_thid);
            }
            adxm_vint_cnt += 1;
        }
        SVM_ExecSvrVint();
        adxps2_exec_vint = 0;
    }
    if (adxm_old_cbf != 0) {
        return adxm_old_cbf(arg);
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
void ADXPS2_ResumeIdleThrd(void)
{
    if (adxm_ResumeThread(D_003C814C) == D_003C814C) {
        func_00325290(D_003C814C);
    }
    if (GetD003C80A8_325610() == 1) {
        if (adxm_ResumeThread(D_003C8150) == D_003C8150) {
            func_00325290(D_003C8150);
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0
void ADXPS2_WakeupMainThrd(void)
{
    struct ThreadParam info;

    if (D_003C80FC == 1) {
        ReferThreadStatus(D_003C8148, &info);
        if (info.status == 4 || info.status == 0xC) {
            if (WakeupThread(D_003C8148) == D_003C8148) {
                D_003C80FC = 0;
            }
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0
int ADXPS2_ExecServerEx(void) {
    if (adxps2_server_busy == 0) {
        adxps2_server_busy = 1;
        ADXT_ExecServer();
        ADXT_ExecFsSvr();
        adxps2_server_busy = 0;
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
void ADXPS2_SetupThrd(Adxps2ThreadPrm *prm) {
    AdxmThreadPrm tprm;
    AdxmThreadPrm *tprmp;
    if (prm != 0) {
        /* matching construct: permuter — the copy of the main priority is written first */
        tprm.mainPrio = prm->mainPrio;
        tprm.lockPrio = prm->lockPrio;
        tprm.safePrio = prm->safePrio;
        tprm.vsyncPrio = prm->vsyncPrio;
        tprm.fsPrio = tprm.vsyncPrio + 1;
        tprm.mwIdlePrio = ADXPS2_MWIDLE_PRIO;
        tprmp = &tprm;
    } else {
        tprmp = 0;
    }
    ADXM_SetupThrd(tprmp);
}

// cc: ee-gcc2.96 -O2 -G0
void ADXPS2_ExecServerLocked(void) {
    ADXM_Lock();
    if (adxps2_server_busy == 0) {
        adxps2_server_busy = 1;
        ADXM_Unlock();
        ADXT_ExecServer();
        ADXT_ExecFsSvr();
        adxps2_server_busy = 0;
    } else {
        ADXM_Unlock();
    }
}

// cc: ee-gcc2.96 -O2 -G0
Sint32 ADXPS2_GetNumDataSjtmp(ADXT adxt, Sint32 chno)
{
    PS2RNA ps2rna;
    PS2PSJ psj;
    SJ sjtmp;

    ps2rna = (PS2RNA)adxt->rna;
    psj = ps2rna->psj[chno];
    sjtmp = psj->sjtmp;
    return (Uint32)sjtmp->vtbl->GetNumData(sjtmp, 1) >> 1;
}

// cc: ee-gcc2.96 -O2 -G0
unsigned int ADXPS2_GetNumRoomSjtmp(AdxtObj *adxt, int ch) {
    SfdSj *sj = adxt->rna->psj[ch]->sjuni;
    return (unsigned int)sj->vtbl->getNumData(sj, SJ_LIN_FREE) >> 1;
}

// cc: ee-gcc2.96 -O2 -G0
Sint32 ADXPS2_GetNumDataSjiop(ADXT adxt, Sint32 chno)
{
    PS2RNA ps2rna;
    PS2PSJ psj;

    ps2rna = (PS2RNA)adxt->rna;
    psj = ps2rna->psj[chno];
    return (Uint32)SJRMT_GetNumData(psj->sjiop, 1) >> 1;
}

// cc: ee-gcc2.96 -O2 -G0
unsigned int ADXPS2_GetNumRoomSjiop(AdxtObj *adxt, int ch) {
    return (unsigned int)SJRMT_GetNumData(adxt->rna->psj[ch]->sjrmt, SJ_LIN_FREE) >> 1;
}

// cc: ee-gcc2.96 -O2 -G0
int ADXPS2_LoadFcacheDvd(int *p)
{
    int ret = 0;
    if (p != 0) ret = func_00333CE0(p[0], p[2], p[3], p[1]);
    else func_00333CE0((int)p, 0, 0, 0);
    return ret;
}

// cc: ee-gcc2.96 -O2 -G0
int ADXPS2_LoadFcacheDvdMem(AdxFcachePrm *prm, char *list, int listlen)
{
    int size = 0;

    if (prm != 0) {
        size = dvCiSetFcache(list, listlen, prm->buf, prm->bufsize, prm->fnamelen);
    } else {
        dvCiLoadFcache(0, 0, 0, 0);
    }
    return size;
}

// cc: ee-gcc2.96 -O2 -G0
void ADXPS2_SetRdModeDvd(AdxDvdFsPrm *prm)
{
    if (prm != 0) {
        dvCiSetRdMode(prm->trycount, prm->spindlctrl, prm->datapattern, prm->rdmode);
        dvCiSetRootDir(prm->rootdir);
        return;
    }
    dvCiSetRdMode(0, 0, 0, 0);
    dvCiSetRootDir(0);
}

// cc: ee-gcc2.96 -O2 -G0
int ADXPS2_LoadFcacheHost(AdxFcachePrm *prm)
{
    int size;

    if (prm != 0) {
        size = htCiLoadFcache(prm->flist, prm->buf, prm->bufsize, prm->fnamelen);
    } else {
        size = htCiLoadFcache(0, 0, 0, 0);
    }
    return size;
}

// cc: ee-gcc2.96 -O2 -G0
void ADXPS2_SetRdModeHost(AdxHstFsPrm *prm)
{
    if (prm != 0) {
        htCiSetOpenMode(prm->openmode);
        htCiSetRootDir(prm->rootdir);
        return;
    }
    htCiSetOpenMode(0);
    htCiSetRootDir(0);
}
