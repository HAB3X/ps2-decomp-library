/* cvfsclose: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
void cvFsError(const Sint8 *msg);                           
static void releaseCvFsHn(CVFS cvfs);                      

// 100% matching!
void cvFsClose(CVFS cvfs)
{
    if (cvfs == NULL) 
    {
        cvFsError((const Sint8*)"cvFsClose #1:handle error");
        return;
    }
    
    if (cvfs->vtbl->Close != NULL) 
    {
        cvfs->vtbl->Close(cvfs->obj);
        
        releaseCvFsHn(cvfs);
        return;
    }
    else 
    {
        cvFsError((const Sint8*)"cvFsClose #2:vtbl error");
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void cvFsClose(CVFSHandle* fs_handle) {
    if (fs_handle == NULL) {
        cvFsError("cvFsClose #1:handle error");
        return;
    }

    if (fs_handle->device->unk14 != NULL) {
        fs_handle->device->unk14(fs_handle->unk4);
    } else {
        cvFsError("cvFsClose #2:vtbl error");
        return;
    }

    releaseCvFsHn(fs_handle);
}
