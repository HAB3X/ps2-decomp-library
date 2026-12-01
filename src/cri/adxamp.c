/* adxamp: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void ADXAMP_Init(void)
{
    if (adxamp_init_cnt == 0) {
        memset(adxamp_obj, 0, sizeof(adxamp_obj));
    }
    adxamp_init_cnt++;
}

// cc: ee-gcc2.96 -O2 -G0
void ADXAMP_Finish(void)
{
    if (--adxamp_init_cnt == 0) {
        memset(adxamp_obj, 0, sizeof(adxamp_obj));
    }
}

// cc: ee-gcc2.96 -O2 -G0
AdxAmpObj *ADXAMP_Create(int maxnch, SfdSj **sji, SfdSj **sjo)
{
    AdxAmpObj *amp;
    int i;
    int ch;

    for (i = 0; i < ADXAMP_MAX_OBJ; i++) {
        if (adxamp_obj[i].used == 0) {
            break;
        }
    }
    if (i == ADXAMP_MAX_OBJ) {
        return 0;
    }
    ADXCRS_Lock();
    amp = &adxamp_obj[i];
    amp->maxnch = maxnch;
    for (ch = 0; ch < maxnch; ch++) {
        amp->nsmpl[ch] = 0;
        amp->sji[ch] = sji[ch];
        amp->sjo[ch] = sjo[ch];
    }
    amp->sfreq = 44100;
    amp->stat = ADXAMP_STAT_STOP;
    amp->nfrm = 0;
    amp->frmlen = 0.1f;
    amp->nch = maxnch;
    amp->frmprd = 0.1f;
    amp->used = 1;
    ADXCRS_Unlock();
    return amp;
}

// cc: ee-gcc2.96 -O2 -G0
void ADXAMP_Destroy(ADX_AMP *amp) {
    if (amp != 0) {
        Forward33B658_33E678();
        func_003A52F0(amp, 0, sizeof(ADX_AMP));
        Forward33B670_33E690();
    }
}

// cc: ee-gcc2.96 -O2 -G0
void ADXAMP_Start(struct AMP *amp)
{
    struct SJI buf;
    int i;
    OBJ *o;
    int n;

    for (i = 0; i < amp->f2; i++) {
        amp->f14[i] = 0;
    }
    amp->f2C = 0;
    {
        for (i = 0; i < amp->f2; i++) {
            o = amp->f4[i];
            o->vt->f14(o);
            n = o->vt->f24(o, 0);
            o->vt->f18(o, 0, n, &buf);
            func_003A52F0(buf.p, 0, buf.len);
            o->vt->f1C(o, 0, &buf);
        }
    }
    {
        for (i = 0; i < amp->f2; i++) {
            o = amp->fC[i];
            o->vt->f14(o);
            n = o->vt->f24(o, 0);
            o->vt->f18(o, 0, n, &buf);
            func_003A52F0(buf.p, 0, buf.len);
            o->vt->f1C(o, 0, &buf);
        }
    }
    amp->f1 = 2;
}

// cc: ee-gcc2.96 -O2 -G0
void adxamp_extract(AdxAmpObj *amp)
{
    SfdSjChunk ck;
    SfdSjChunk rec;
    short *sample;
    int *out;
    int ch;
    int frm;
    int navail;
    int nroom;
    int n;
    int got;
    int count;
    int peak;
    int value;
    int i;
    int k;

    frm = (int)(amp->sfreq * amp->frmlen);
    for (ch = 0; ch < amp->nch; ch++) {
        navail = amp->sji[ch]->vtbl->getNumData(amp->sji[ch], 1) / 2 / frm;
        nroom = amp->sjo[ch]->vtbl->getNumData(amp->sjo[ch], 0) / 16;
        n = navail < nroom ? navail : nroom;
        for (i = 0; i < n; i++) {
            peak = 0;
            for (got = 0; got < frm; got += count) {
                amp->sji[ch]->vtbl->getChunk(amp->sji[ch], 1, (frm - got) * 2, &ck);
                count = ck.len / 2;
                for (sample = (short *)ck.data, k = 0; k < count; k++, sample++) {
                    value = *sample;
                    if (value < 0) {
                        value = -value;
                    }
                    if (peak < value) {
                        peak = value;
                    }
                }
                amp->sji[ch]->vtbl->putChunk(amp->sji[ch], 0, &ck);
            }
            amp->sjo[ch]->vtbl->getChunk(amp->sjo[ch], 0, 16, &rec);
            if (rec.len == 0) {
                for (;;) {
                }
            }
            out = (int *)rec.data;
            out[0] = peak;
            out[1] = amp->nsmpl[ch];
            out[2] = amp->sfreq;
            out[3] = frm;
            amp->sjo[ch]->vtbl->putChunk(amp->sjo[ch], 1, &rec);
            amp->nsmpl[ch] += frm;
            amp->nfrm++;
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0
void ADXAMP_ExecHndl(AdxAmpObj *amp)
{
    if (amp->stat == ADXAMP_STAT_EXEC) {
        adxamp_extract(amp);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void ADXAMP_ExecServer(void)
{
    AdxAmpObj *amp;
    int i;

    for (i = 0, amp = adxamp_obj; i < ADXAMP_MAX_OBJ; i++, amp++) {
        if (amp->used == 1) {
            ADXAMP_ExecHndl(amp);
        }
    }
}
