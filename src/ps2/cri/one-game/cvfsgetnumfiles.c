/* cvfsgetnumfiles: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
void cvFsError(const Sint8 *msg);  
Sint32 getNumFiles(const Sint8 *devname);                                
Sint32 getNumFilesAll();                              
  
// 100% matching!
Sint32 cvFsGetNumFiles(const Sint8 *devname)
{
    Sint32 val;

    if (devname == NULL)
    {
        val = getNumFilesAll();
    } 
    else
    {
        val = getNumFiles(devname);
    }
    
    if (val == 0)
    {
        cvFsError((const Sint8*)"cvFsGetNumFiles #1:file info error");
    }
    
    return val;
}
