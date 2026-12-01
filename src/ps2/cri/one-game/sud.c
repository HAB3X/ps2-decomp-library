/* sud: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2 -G0
extern Sint32 sud_init_cnt;

void SUD_Finish() {
    if (sud_init_cnt > 0) {
        sud_init_cnt--;
    }
}

// cc: ee-gcc2.96 -O2 -G0
extern Char8 sud_ver_str[] = "\nCRI SUD/PS2EE Ver.0.01 Build:Sep 26 2002 11:15:26\n";

Char8* sud_GetVersionStr() {
    return &sud_ver_str;
}

// cc: ee-gcc2.96 -O2 -G0 -g3
void SUD_MakePicUsrDat(Char8* usr_dat, s32 arg1, Sint32* fmt_type) {
    Char8 buffer[16];
    Char8* cur_dat;

    strncpy(usr_dat, "<SUDPS_><000000>", 8);
    sprintf(buffer, "<%06X>", 4);
    cur_dat = usr_dat + 0x10;
    strcat(usr_dat, buffer);
    strncpy(cur_dat, "00", 2);
    SUD_SetFmtTypeToBuf(cur_dat, fmt_type);
    strcat(cur_dat, "\n");
}

// cc: ee-gcc2.96 -O2 -G0
void SUD_SetFmtTypeToBuf(Char8* buf, Sint32* fmt_types) {
    Char8* fmts1[2] = {"A", "D"};
    Char8* fmts2[2] = {"N", "C"};
    strncpy(buf + 2, fmts1[fmt_types[0]], 1);
    strncpy(buf + 3, fmts2[fmt_types[1]], 1);
}
