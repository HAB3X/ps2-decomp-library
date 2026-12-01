/* cvfsremovedir: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
void cvFsError(const Sint8 *msg);                            
static void getDefDev(Sint8 *dev);                               
static CVFS_IF getDevice(const Sint8 *devname);    
void getDevName(Sint8 *dname, Sint8 *fname, const Sint8 *fn);                          

// 100% matching!
Sint32 cvFsRemoveDir(const Sint8 *dirname)
{
    Sint32 ret;
	CVFS_IF cvfsif;
	Sint8 dev[297];
	Sint8 dir[297];

    ret = -1;

    if (dirname == NULL) 
    {
        cvFsError((const Sint8*)"cvFsRemoveDir #1:illegal directory name");
        
        return ret;
    }

    getDevName(dev, dir, dirname);
    
    if (dir[0] == '\0') 
    {
        cvFsError((const Sint8*)"cvFsRemoveDir #1:illegal directory name");
        
        return ret;
    }
    
    if (dev[0] == '\0') 
    {
        getDefDev(dev);
        
        if (dev[0] == '\0') 
        {
            cvFsError((const Sint8*)"cvFsRemoveDir #2:illegal device name");
            
            return ret;
        }
    }
    
    cvfsif = getDevice(dev); 
    
    if (cvfsif == NULL) 
    {
        cvFsError((const Sint8*)"cvFsRemoveDir #3:device not found");
        
        return ret;
    }
    
    if (cvfsif->RemoveDir == NULL) 
    {
        cvFsError((const Sint8*)"cvFsRemoveDir #4:vtbl error");
        
        return ret;
    }

    ret = cvfsif->RemoveDir(dir);

    return ret; 
}
