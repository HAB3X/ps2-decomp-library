/* cvfstell: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
void cvFsError(const Sint8 *msg);

// 100% matching!
Sint32 cvFsTell(CVFS cvfs) 
{
    Sint32 val;

    if (cvfs == NULL) 
    {
        cvFsError((const Sint8*)"cvFsTell #1:handle error");
        
        return 0;
    }

    if (cvfs->vtbl->Tell != NULL) 
    {
        val = cvfs->vtbl->Tell(cvfs->obj);
    }
    else 
    {
        val = 0;
        
        cvFsError((const Sint8*)"cvFsTell #2:vtbl error");
    }

    return val;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 cvFsTell(CVFSHandle* fs_handle) {
    Sint32 offset;

    if (fs_handle == NULL) {
        cvFsError("cvFsTell #1:handle error");
        return 0;
    }

    if (fs_handle->device->unk1C != NULL) {
        offset = fs_handle->device->unk1C(fs_handle->unk4);
    } else {
        offset = 0;
        cvFsError("cvFsTell #2:vtbl error");
    }

    return offset;
}
