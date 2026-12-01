/* cvfsgetfilesize: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
void cvFsError(const Sint8 *msg);                            
static void getDefDev(Sint8 *dev);                               
static CVFS_IF getDevice(const Sint8 *devname);    
void getDevName(Sint8 *dname, Sint8 *fname, const Sint8 *fn); 

// 100% matching!
Sint32 cvFsGetFileSize(const Sint8 *fname)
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
    
    if (cvfsif->GetFileSize == NULL) 
    {
        cvFsError((const Sint8*)"cvFsGetFileSize #4:vtbl error");
        
        return val;
    }

    val = cvfsif->GetFileSize(file);

    return val; 
}
