/* adxerr: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void ADXERR_CallErrFunc1(const char *msg)
{
    strncpy(adxerr_msg, msg, 0xFF);
    if (adxerr_func != 0) {
        adxerr_func(adxerr_obj, adxerr_msg);
    }
    SVM_CallErr(adxerr_msg);
}

// cc: ee-gcc2.96 -O2 -G0
void ADXERR_CallErrFunc2(const char *code, const char *msg)
{
    strncpy(adxerr_msg, code, 0xFF);
    strncat(adxerr_msg, msg, 0xFF);
    if (adxerr_func != 0) {
        adxerr_func(adxerr_obj, adxerr_msg);
    }
    SVM_CallErr(adxerr_msg);
}

// cc: ee-gcc2.96 -O2 -G0
void ADXERR_ItoA(Sint32 val, Sint8 *str, Sint32 len)
{
    Sint32 ncol;
    Sint32 i;

    i = 0;
    while (i < 0x20) {
        str[i] = val % 10;
        val = val / 10;
        if (val == 0) {
            str[i] = 0;
            break;
        }
        i++;
    }
    ncol = strlen(D_007588D0);
    if (ncol >= len - 1) {
        ncol = len - 1;
    }
    for (i = 0; i < ncol; i++) {
        str[i] = D_007588D0[ncol - 1 - i];
    }
    str[i] = 0;
}

// cc: ee-gcc2.96 -O2 -G0
void ADXERR_ItoA2(Sint32 val, Sint32 val2, Sint8 *str, Sint32 len) {
    ADXERR_ItoA(val, str, len);
    strncat((char *)str, (const char *)D_00456938, (len - strlen((const char *)str)) - 1);
    ADXERR_ItoA(val2, &str[strlen((const char *)str)], 4 - strlen((const char *)str));
}
