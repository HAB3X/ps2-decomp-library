/* cvfsdeletefile: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
typedef void (*CVFS_ERRFN)(void* cvfs_errobj, const Char8* msg, void* obj);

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
    void    (*SetSctLen)(void* dev);
    Sint32  (*GetNumTr)(void* dev);
    void    (*unk3C)();
    void    (*unk40)();
    Sint32  (*GetNumFilesAll)();
    void    (*unk48)();
    Sint32  (*GetMaxByteRate)(void* dev);
    void    (*unk50)();
    void    (*unk54)();
    void    (*unk58)(char*);
    void    (*unk5C)();
    void    (*unk60)();
    void    (*unk64)();
} CVFS_VTBL;

typedef struct cvfs_obj 
{
    CVFS_VTBL* vtbl;
    void*      dev;
    Sint32     unk8;
    Sint32     unkC;
} CVFS_OBJ;

typedef CVFS_OBJ *CVFS;

void cvFsError(const Char8* msg);                                   
void getDefDev(Char8* fname);                               
CVFS getDevice(const Char8 *devname);    
void getDevName(Char8* devname, Char8* fname, const Char8* dirname);   

Sint32 cvFsDeleteFile(const Char8* dirname) 
{
    char devname[297];
    char fname[297];
    CVFS_VTBL *cvfs;

    if (dirname == 0) 
    {
        cvFsError("cvFsDeleteFile #1:illegal file name");
        return -1;
    }

    getDevName(devname, fname, dirname);

    if (fname[0] == 0) 
    {
        cvFsError("cvFsDeleteFile #1:illegal file name");
        return -1;
    }

    if (devname[0] == 0) 
    {
        getDefDev(devname);
        if (devname[0] == 0) 
        {
            cvFsError("cvFsDeleteFile #2:illegal device name");
            return -1;
        }
    }

    cvfs = (CVFS_VTBL *)getDevice(devname);

    if (cvfs == NULL) 
    {
        cvFsError("cvFsDeleteFile #3:device not found");
        return -1;
    }

    if (cvfs->unk58 == NULL) 
    {
        cvFsError("cvFsDeleteFile #4:vtbl error");
        return -1;
    }

    cvfs->unk58(fname);

    // no return ...
}
