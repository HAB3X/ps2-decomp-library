/* cvfsgetfreesize: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2
typedef void (*CVFS_ERRFN)(void* cvfs_errobj, const Char8* msg, void* obj);

typedef struct _cvfs_vtbl
{
    void    (*ExecServer)();
    void    (*EntryErrFunc)(void* func, void* obj);
    Sint32  (*GetFileSize)(const Char8* dirname);
    Sint32  (*GetFreeSize)();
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
    Sint32  (*GetFileSizeEx)(const Char8* dirname, void* unused);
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
void getDefDev(Char8* devname);                        
static CVFS_NAME_OBJ D_01E2A604[32];

// 100% matching!
Sint32 cvFsGetFreeSize(Char8* fname) 
{
    CVFS cvfs;
    Char8 devname[297];
    Sint32 size;
    Sint32 nameln;
    Sint32 i;
    
    size = 0;
    
    if ((fname == NULL) || (fname[0] == '\0'))
    {
        getDefDev(devname);
        
        if (devname[0] == '\0')
        {
            cvFsError("cvFsGetFreeSize #5:device not found");
            
            return 0;
        }
    } else {
        memcpy(devname, fname, strlen(fname) + 1);
    }
    
    nameln = strlen(devname);
    
    if (nameln <= 0) 
    {
        cvFsError("cvFsGetFreeSize #5:device not found");
        
        return 0;
    }
    
    for (i = 0; i < 32; i++)
    {
        if (strncmp(devname, &D_01E2A604[i].name, nameln) == 0) 
        {
            cvfs = (CVFS)&D_01E2A604[i].dev;
            
            if (cvfs->vtbl == NULL) 
            {
                cvFsError("cvFsGetFreeSize #6:vtbl error");
                
                return 0;
            } 

            if (cvfs->vtbl->GetFreeSize != NULL) 
            {
                size = cvfs->vtbl->GetFreeSize();
            }
        }
    }
    
    return size;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
typedef unsigned int size_t;
size_t strlen(const char* str);
int   strncmp(char *, char *, int);
void cvFsError(const Sint8 *msg);                         
static void getDefDev(Sint8 *dev);                      
static CVF_FS_TBL cvfs_tbl[32];

// 100% matching!
Sint32 cvFsGetFreeSize(Sint8 *devname)
{
    Sint32 val;
	Sint32 len;
	Sint32 lp;
	CVFS_IF cvfsif;
	Sint8 dev[297];
    
    val = 0;
    
    if ((devname == NULL) || (devname[0] == '\0'))
    {
        getDefDev(dev);
        
        if (dev[0] == '\0')
        {
            cvFsError((const Sint8*)"cvFsGetFreeSize #5:device not found");
            
            return val;
        }
    } 
    else
    {
        memcpy(dev, devname, strlen((const char*)devname) + 1);
    }
    
    len = strlen((const char*)dev);
    
    if (len <= 0) 
    {
        cvFsError((const Sint8*)"cvFsGetFreeSize #5:device not found");
        
        return val;
    }
    
    for (lp = 0; lp < 32; lp++)
    {
        if (strncmp((char*)dev, (char*)&cvfs_tbl[lp].dname, len) == 0) 
        {
            cvfsif = cvfs_tbl[lp].vtbl;
            
            if (cvfsif == NULL) 
            {
                cvFsError((const Sint8*)"cvFsGetFreeSize #6:vtbl error");
                
                return 0;
            } 

            if (cvfsif->GetFreeSize != NULL) 
            {
                val = cvfsif->GetFreeSize();
            }
        }
    }
    
    return val;
}
