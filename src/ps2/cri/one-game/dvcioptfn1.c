/* dvcioptfn1: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2 -G0 -g2
Sint32 dvCiOptFn1(DVG_CI handl, Sint32 arg1) {
    Sint32 result = 0;
    if (!handl) {
        return 0;
    }

    switch (arg1) {
        case 0xC8:
            result = dvci_getnumtr_upper(handl);
            break;
        case 0xC9:
            result = dvci_getnumtr_lower(handl);
            break;
        case 0xCA:
            result = dvci_filesize_upper(handl);
            break;
        case 0xCB:
            result = dvci_filesize_lower(handl);
            break;
        case 0xCC:
            result = dvci_filesize_upper(handl);
            break;
        case 0xCD:
            result = dvci_filesize_lower(handl);
            break;
        case 0x12B:
            result = 1;
            break;
    }

  return result;
}
