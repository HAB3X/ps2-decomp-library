/* mwplysetdisppos: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: mwcps2-2.3.3-000906 -sdatathreshold 0 -O3,p -sym on
MDSIZE_WORK mdSize;

// 100% matching!
void mwPlySetDispPos(MWPLY mwply, float lx, float ly) 
{
    mdSize.sDispX = lx;
    mdSize.sDispY = ly;
}
