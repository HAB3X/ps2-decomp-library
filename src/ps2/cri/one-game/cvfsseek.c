/* cvfsseek: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
void cvFsError(const Sint8 *msg);                       

// 100% matching!
Sint32 cvFsSeek(CVFS cvfs, Sint32 nsct, CVE_FS_SK sk_mode)
{
    Sint32 val;

    if (cvfs == NULL) 
    {
        cvFsError((const Sint8*)"cvFsSeek #1:handle error");
        
        return CVE_FS_SK_SET;
    }
    
    if (cvfs->vtbl->Seek != NULL) 
    {
        val = cvfs->vtbl->Seek(cvfs->obj, nsct, sk_mode);
    } 
    else 
    {
        val = CVE_FS_SK_SET;
        
        cvFsError((const Sint8*)"cvFsSeek #2:vtbl error");
    }
    
    return val;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 cvFsSeek(CVFSHandle* fs_handle, Sint32 offset, Sint32 whence) {
    Sint32 ret;

    if (fs_handle == NULL) {
        cvFsError("cvFsSeek #1:handle error");
        return 0;
    }

    if (fs_handle->device->unk18 != NULL) {
        ret = fs_handle->device->unk18(fs_handle->unk4, offset, whence);
    } else {
        ret = 0;
        cvFsError("cvFsSeek #2:vtbl error");
    }

    return ret;
}
