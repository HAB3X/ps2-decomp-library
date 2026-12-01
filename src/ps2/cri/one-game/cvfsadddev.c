/* cvfsadddev: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2
typedef struct _cvfs_vtbl
{
    void    (*ExecServer)();
    void    (*EntryErrFunc)(void* func, void* obj);
    Sint32  (*GetFileSize)(const Char8* fname);
    void    (*unkC)();
    void*   (*Open)(Char8* fname, void* unused, Sint32 rw);
    void    (*Close)(void* dev);
    Sint32  (*Seek)(void* dev, Sint32 ofst, Sint32 whence);
    Sint32  (*Tell)(void* dev);
    Sint32  (*ReqRd)(void* dev, Sint32 nsct, Sint8* buf);
    void    (*unk24)();
    void    (*StopTr)(void* dev);
    Sint8   (*GetStat)(void* dev);
    Sint32  (*GetSctLen)();
    void    (*unk34)();
    Sint32  (*GetNumTr)(void* dev);
    void    (*unk3C)();
    void    (*unk40)();
    void    (*unk44)();
    void    (*unk48)();
    Sint32  (*GetMaxByteRate)(void* dev);
    void    (*unk50)();
    void    (*unk54)();
    void    (*unk58)();
    void    (*unk5C)();
    void    (*unk60)();
    void    (*unk64)();
} CVFS_VTBL;

typedef struct cvfs_obj 
{
    CVFS_VTBL* vtbl;
    void*      dev;
} CVFS_OBJ;

typedef CVFS_OBJ *CVFS;

extern CVFS_VTBL* addDevice(const Char8 *device_name, CVFS_VTBL* (*device_provider)());
extern void cvFsError(const Char8* msg);                                
extern void cvFsCallUsrErrFn(Sint32* errobj, Sint32 arg1, Sint32 arg2);

void cvFsAddDev(const Char8 *device_name, CVFS_VTBL* (*device_provider)(), Sint32 arg2) {
    CVFS_VTBL* device;

    if (device_name == 0) {
        cvFsError("cvFsAddDev #1:illegal device name");
        return;
    }
    
    if (device_provider == 0) {
        cvFsError("cvFsAddDev #2:illegal I/F func name");
        return;
    }
    
    device = addDevice(device_name, device_provider);

    if (device->EntryErrFunc != NULL) {
        device->EntryErrFunc(&cvFsCallUsrErrFn, 0);
    }
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void cvFsAddDev(const Char8* device_name, const Char8* arg1, Sint32 arg2) {
    CVFSDevice* device;

    cvfs_build;

    if (device_name == NULL) {
        cvFsError("cvFsAddDev #1:illegal device name");
        return;
    }

    if (arg1 == NULL) {
        cvFsError("cvFsAddDev #2:illegal I/F func name");
        return;
    }

    device = addDevice(device_name, arg1);
    
    if (device == NULL) {
        cvFsError("cvFsAddDev #3:failed added a device");
        return;
    }

    if (device->EntryErrFunc != NULL) {
        device->EntryErrFunc(cvFsCallUsrErrFn, NULL);
    }
}
