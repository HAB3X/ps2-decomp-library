/* load: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
int load_flist(char *path, void *buf)
{
    CdlFile file;
    CdRMode mode;
    char drv[5];

    *(DrvName *)drv = *(DrvName *)path;
    drv[4] = 0;
    if (strcasecmp(drv, D_004544F0) == 0)
        return htci_load_flist(path + 4, buf);
    func_003A52F0(D_003D9EE8, 0, 0x80);
    func_00333390(path, D_003D9EE8);
    PushGlobalD8478History_331C78(0x9000);
    while (func_00398DA0(1) == 1)
        ;
    PushGlobalD8478History_331C78(0x9001);
    PushGlobalD8478History_331C78(0x9100);
    if (dvCiCdSearchFile(&file, D_003D9EE8) == 0) {
        PushGlobalD8478History_331C78(0x9101);
        return 0;
    }
    PushGlobalD8478History_331C78(0x9102);
    mode.trycount = 0;
    mode.spindlctrl = 1;
    mode.datapattern = 0;
    mode.pad = 0;
    PushGlobalD8478History_331C78(0x9200);
    if (sceCdRead(file.lsn, 2, buf, &mode) == 0) {
        PushGlobalD8478History_331C78(0x9201);
        return 0;
    }
    PushGlobalD8478History_331C78(0x9202);
    PushGlobalD8478History_331C78(0x9300);
    while (func_00398DA0(1) == 1)
        ;
    PushGlobalD8478History_331C78(0x9301);
    return 1;
}
