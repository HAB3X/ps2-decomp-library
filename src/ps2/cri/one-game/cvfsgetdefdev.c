/* cvfsgetdefdev: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
static Sint8 cvfs_defdev[9];

// 100% matching!
Sint8* cvFsGetDefDev(void)
{
    return cvfs_defdev;
}
