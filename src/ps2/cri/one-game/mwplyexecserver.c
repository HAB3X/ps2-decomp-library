/* mwplyexecserver: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: mwcps2-2.3.3-000906 -sdatathreshold 0 -O3,p -sym on
int sceGsSyncPath(int mode, u_short timeout);
void readMpeg();
void setImageTag(unsigned int* tags, void* image);
void vbrank_draw();
int movie_draw;
RMI_WORK rmi;
u_long128 test_tag[1400];
VoBuf voBuf;

// 100% matching!
void mwPlyExecServer(void)
{
    movie_draw = 0;

    do 
    {
        readMpeg();
    } while ((movie_draw == 0) && (rmi.iMovieState != 3));
    
    sceGsSyncPath(0, 0);
    
    setImageTag((unsigned int*)test_tag, voBuf.data);
    
    vbrank_draw();
    
    voBuf.count--;
}
