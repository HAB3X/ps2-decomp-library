/* cvfsreqrd: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
void cvFsError(const Sint8 *msg);                        

// 100% matching!
Sint32 cvFsReqRd(CVFS cvfs, Sint32 nsct, void *buf)
{
    Sint32 val;

    if (cvfs == NULL) 
    {
        cvFsError((const Sint8*)"cvFsReqRd #1:handle error");
        
        return 0;
    }
    
    if (cvfs->vtbl->ReqRd != NULL) 
    {
        val = cvfs->vtbl->ReqRd(cvfs->obj, nsct, buf);
    } 
    else 
    {
        val = 0;
        
        cvFsError((const Sint8*)"cvFsReqRd #2:vtbl error");
    }
    
    return val;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 cvFsReqRd(CVFSHandle* fs_handle) {
    Sint32 ret;

    if (fs_handle == NULL) {
        cvFsError("cvFsReqRd #1:handle error");
        return 0;
    }

    if (fs_handle->device->ReqRd != NULL) {
        ret = fs_handle->device->ReqRd(fs_handle->unk4);
    } else {
        ret = 0;
        cvFsError("cvFsReqRd #2:vtbl error");
    }

    return ret;
}
