/* cvfsgetstat: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
void cvFsError(const Sint8 *msg);                               

// 100% matching!
CVE_FS_ST cvFsGetStat(CVFS cvfs)
{
    CVE_FS_ST val;

    val = CVE_FS_ST_ERR;
    
    if (cvfs == NULL) 
    {
        cvFsError((const Sint8*)"cvFsGetStat #1:handle error");
        
        return val;
    }
    
    if (cvfs->vtbl->GetStat != NULL) 
    {
        val = cvfs->vtbl->GetStat(cvfs->obj); 
    }
    else 
    {
        cvFsError((const Sint8*)"cvFsGetStat #2:vtbl error");
    }
    
    return val;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 cvFsGetStat(CVFSHandle* fs_handle) {
    Sint32 stat = 3;

    if (fs_handle == NULL) {
        cvFsError("cvFsGetStat #1:handle error");
        return 3;
    }

    if (fs_handle->device->GetStat != NULL) {
        stat = fs_handle->device->GetStat(fs_handle->unk4);
    } else {
        cvFsError("cvFsGetStat #2:vtbl error");
    }

    return stat;
}
