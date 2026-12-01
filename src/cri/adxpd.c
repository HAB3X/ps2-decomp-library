/* adxpd: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
struct PD *ADXPD_Create(void)
{
    int i;
    struct PD *e;
    for (i = 0; i < 0x10; i++) if (D_003EB858[i].f0 == 0) break;
    if (i == 0x10) return 0;
    e = &D_003EB858[i];
    func_003A52F0(e, 0, 0x3C);
    e->f0 = 1;
    e->f4 = i;
    e->f8 = 0;
    e->fC = 0;
    ADX_GetCoefficient(500, 0xAC44, &e->f30, &e->f32);
    func_003A52F0(e->f28, 0, 8);
    return e;
}

// cc: ee-gcc2.96 -O2 -G0
int ADXPD_EntrySte(AdxPdObj *pd, unsigned char *ibuf, int nblk, short *obufl, short *obufr) {
    if (pd->stat == ADXPD_STAT_STOP) {
        pd->obufr = obufr;
        pd->ibuf = ibuf;
        pd->nblk = nblk;
        pd->obufl = obufl;
        pd->channels = ADXPD_CH_STEREO;
        return 1;
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
void ADXPD_ExecHndl(AdxPdObj *pd)
{
    if (pd->stat == ADXPD_STAT_DECODE_QUEUED) {
        pd->stat = ADXPD_STAT_DECODING;
    }
    if (pd->stat != ADXPD_STAT_DECODING) {
        return;
    }
    if (pd->channels == ADXPD_CH_MONO) {
        pd->nblk_decoded = ADX_DecodeMono4(pd->ibuf, pd->nblk, pd->obufl, pd->dly[0], pd->k0,
                                           pd->k1, &pd->seed, pd->mul, pd->add);
    } else {
        pd->nblk_decoded = ADX_DecodeSte4(pd->ibuf, pd->nblk, pd->obufl, pd->dly[0], pd->obufr,
                                          pd->dly[1], pd->k0, pd->k1, &pd->seed, pd->mul, pd->add);
        if (pd->nblk_decoded % 2 == 1) {
            adxpd_error();
        }
    }
    pd->stat = ADXPD_STAT_DECEND;
}

// cc: ee-gcc2.96 -O2 -G0
void ADXPD_ExecServer(void) {
    int i;
    for (i = 0; i < ADXPD_MAX_OBJ; i++) {
        if (adxpd_obj[i].used == 1) {
            ADXPD_ExecHndl(&adxpd_obj[i]);
        }
    }
}
