/* cvfsgetfilesizeex: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2
typedef void (*CVFS_ERRFN)(void* cvfs_errobj, const Char8* msg, void* obj);

typedef struct _cvfs_vtbl
{
    void    (*ExecServer)();
    void    (*EntryErrFunc)(void* func, void* obj);
    Sint32  (*GetFileSize)(const Char8* dirname);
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
    Sint32  (*ChangeDir)(const Char8* dirname);
    void    (*unk40)();
    Sint32  (*GetNumFilesAll)();
    void    (*unk48)();
    Sint32  (*GetMaxByteRate)(void* dev);
    void    (*unk50)();
    void    (*unk54)();
    Sint32  (*DeleteFile)(const Char8* dirname);
    Sint32  (*GetFileSizeEx)(const Char8* dirname, Char8* fname);
    void    (*unk60)();
    void    (*unk64)();
} CVFS_VTBL;

typedef struct _cvfs_obj 
{
    CVFS_VTBL* vtbl;
    void*      dev;
} CVFS_OBJ;

typedef CVFS_OBJ *CVFS;

typedef struct _cvfs_name_obj
{
    CVFS_OBJ*  dev;
    Char8      name[12];
} CVFS_NAME_OBJ;

typedef CVFS_NAME_OBJ *CVFS_NAME;

void cvFsError(const Char8* msg);                                   
void getDefDev(Char8* fname);                               
CVFS getDevice(const Char8 *devname);    
void getDevName(Char8* devname, Char8* fname, const Char8* dirname);   

// 100% matching!
Sint32 cvFsGetFileSizeEx(const Char8* dirname, int arg1) 
{
    Char8 devname[297];
    Char8 fname[297];
    CVFS cvfs;

    if (dirname == NULL) 
    {
        cvFsError("cvFsGetFileSize #1:illegal file name");
        
        return 0;
    }
    
    getDevName(devname, fname, dirname);
    
    if (fname[0] == '\0') 
    {
        cvFsError("cvFsGetFileSize #1:illegal file name");
        
        return 0;
    }
    
    if (devname[0] == '\0') 
    {
        getDefDev(devname);
        
        if (devname[0] == '\0') 
        {
            cvFsError("cvFsGetFileSize #2:illegal device name");
            
            return 0;
        }
    }
    
    cvfs = getDevice(devname); 
    
    if (cvfs == NULL) 
    {
        cvFsError("cvFsGetFileSize #3:device not found");
        
        return 0;
    }
    
    if (((CVFS_VTBL*)cvfs)->GetFileSizeEx == NULL) 
    {
        cvFsError("cvFsGetFileSize #4:vtbl error");
        
        return 0;
    }

    // same situation as cvFsChangeDir()
    return ((CVFS_VTBL*)cvfs)->GetFileSizeEx(fname, arg1); 
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
void cvFsError(const Sint8 *msg);                            
static void getDefDev(Sint8 *dev);                               
static CVFS_IF getDevice(const Sint8 *devname);    
void getDevName(Sint8 *dname, Sint8 *fname, const Sint8 *fn); 

// 100% matching!
Sint32 cvFsGetFileSizeEx(const Sint8 *fname, void *prm)
{
    Sint32 val;
	CVFS_IF cvfsif;
	Sint8 dev[297];
	Sint8 file[297];

    val = 0;
    
    if (fname == NULL) 
    {
        cvFsError((const Sint8*)"cvFsGetFileSize #1:illegal file name");
        
        return val;
    }
    
    getDevName(dev, file, fname);
    
    if (file[0] == '\0') 
    {
        cvFsError((const Sint8*)"cvFsGetFileSize #1:illegal file name");
        
        return val;
    }
    
    if (dev[0] == '\0') 
    {
        getDefDev(dev);
        
        if (dev[0] == '\0') 
        {
            cvFsError((const Sint8*)"cvFsGetFileSize #2:illegal device name");
            
            return val;
        }
    }
    
    cvfsif = getDevice(dev); 
    
    if (cvfsif == NULL) 
    {
        cvFsError((const Sint8*)"cvFsGetFileSize #3:device not found");
        
        return val;
    }
    
    if (cvfsif->GetFileSizeEx == NULL) 
    {
        cvFsError((const Sint8*)"cvFsGetFileSize #4:vtbl error");
        
        return val;
    }

    val = cvfsif->GetFileSizeEx(file, prm);

    return val; 
}
