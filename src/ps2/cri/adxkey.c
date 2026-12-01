/* adxkey: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
int ADXKEY_CallErrFunc(const char *msg)
{
    if (adxkey_err_func != 0) {
        adxkey_err_func(adxkey_err_obj, msg);
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int ADXKEY_GetDefKey(unsigned short *k0, unsigned short *k1, unsigned short *k2)
{
    if (adxkey_init_cnt == 0) {
        ADXKEY_Init();
    }
    ADXKEY_GenerateKey(CRI_MW, 6, k0, k1, k2);
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int ADXKEY_CallErrFunc(const char *msg)
{
    if (adxkey_err_func != 0) {
        adxkey_err_func(adxkey_err_obj, msg);
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int ADXKEY_GetDefKey(unsigned short *k0, unsigned short *k1, unsigned short *k2)
{
    if (adxkey_init_cnt == 0) {
        ADXKEY_Init();
    }
    ADXKEY_GenerateKey(CRI_MW, 6, k0, k1, k2);
    return 0;
}
