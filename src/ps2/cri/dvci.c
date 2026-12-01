/* dvci: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void **DVCI_GetInterface(void)
{
    (void)D_003D90D0;
    dvCiSetRootDir(0);
    return D_003D90E8;
}

// cc: ee-gcc2.96 -O2 -G0
int dvci_is_exec_hn(void)
{
    int i;
    for (i = 0; i < 40; i++) {
        if (dvci_files[i].used == 1 && dvci_files[i].state == 2) {
            return 1;
        }
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
void dvci_to_large_to_yen(Sint8 *fname) {
    Uint32 len;
    Uint32 lp;

    len = strlen((const char *)fname);

    for (lp = 0; lp < len; lp++) {
        if (fname[lp] == '/') {
            fname[lp] = '\\';
        }
        if ((fname[lp] >= 'a') && (fname[lp] <= 'z')) {
            fname[lp] -= ' ';
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0
struct E_cvfs *dvci_alloc(void)
{
    struct E_cvfs *ret = 0;
    int i;
    for (i = 0; i < 40; i++) {
        if (D_003D9150[i].used == 0) ret = &D_003D9150[i];
    }
    return ret;
}
