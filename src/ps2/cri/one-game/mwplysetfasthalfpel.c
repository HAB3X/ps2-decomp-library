/* mwplysetfasthalfpel: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: mwcps2-2.3.3-000906 -sdatathreshold 0 -O3,p -sym on
typedef struct {
	struct _mwply_if *vtbl;
} MW_PLY_OBJ;
typedef MW_PLY_OBJ *MWPLY;

void mwPlySetFastHalfpel(MWPLY mwply, Sint32 sw){

}
