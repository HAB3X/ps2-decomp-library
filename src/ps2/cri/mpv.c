/* mpv: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
int MPV_CheckDelim(unsigned char *b) {
    int c;
    int r;

    c = b[0];
    c <<= 8;
    c |= b[1];
    c <<= 8;
    c |= b[2];
    c <<= 8;
    c |= b[3];
    if (c == 0x100) {
        r = MPV_DLM_PSC;
    } else if (c == 0x101) {
        r = MPV_DLM_SLICE;
    } else if ((unsigned int)(c - 0x102) < 0xAE) {
        r = MPV_DLM_SLICE_NEXT;
    } else if (c == 0x1B2) {
        r = MPV_DLM_UDSC;
    } else if (c == 0x1B3) {
        r = MPV_DLM_SHC;
    } else if (c == 0x1B5) {
        r = MPV_DLM_ESC;
    } else if (c == 0x1B7) {
        r = MPV_DLM_SEC;
    } else if ((c ^ 0x1B8) == 0) {
        r = MPV_DLM_GSC;
    } else {
        r = 0;
    }
    return r;
}

// cc: ee-gcc2.96 -O2 -G0
char *MPV_BsearchDelim(char *ptr, int n, int mask)
{
    char *p;
    char *lim;
    unsigned int state;
    int c;

    state = 0;
    p = ptr;
    lim = ptr - n;
    while (lim < p) {
        p--;
        c = *p;
        switch (state) {
        case 0:
            state = 1;
            break;
        case 1:
            if (c == 1) state = 2;
            break;
        case 2:
            if (c == 0) {
                state = 3;
            } else if (c != 1) {
                state = 1;
            }
            break;
        case 3:
            if (c == 0) {
                if (mask & MPV_CheckDelim(p)) return p;
                state = 0;
            } else {
                state = (c != 1) ? 1 : 2;
            }
            break;
        }
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int MPV_SkipFrm(MpvHn *mpv, SfdSjChunk *buf, int *ofst) {
    char *data;
    int len;
    char *hit;
    int code;

    if (MPVLIB_CheckHn(mpv) != 0) {
        return mpv_ReportError(0, 0xFF03020A);
    }
    data = buf->data;
    len = buf->len;
    hit = MPV_SearchDelim(data, len, 0xCC);
    code = 0xFF030305;
    if (hit == 0) {
        *ofst = len;
    } else {
        *ofst = hit - data;
        code = 0;
    }
    return mpv_ReportError(mpv, code);
}

// cc: ee-gcc2.96 -O2 -G0
int MPV_DecodePicAtr(MpvHandle *hn, MpvPicSrc *src, int *out)
{
    SjObj *sj;
    int r;

    sj = func_00338B90(src->work, src->size);
    if (sj == 0) return -1;
    r = MPV_DecodePicAtrSj(hn, sj);
    *out = src->size - sj->vt->getNumData(sj, 1);
    sj->vt->destroy(sj);
    return r;
}

// cc: ee-gcc2.96 -O2 -G0
unsigned int MPV_GoNextDelimSj(SjObj *sj)
{
    SjChunk ck;
    SjChunk ck2;
    Sint8 *p;
    unsigned int code;

    while (sj->vt->getChunk(sj, 1, 0x7FFFFFFF, &ck), ck.len >= 4) {
        p = MPV_SearchDelim(ck.data, ck.len, 0xFFFFFFFF);
        if (p == 0) {
            SJ_SplitChunk(&ck, ck.len - 3, &ck, &ck2);
            sj->vt->putChunk(sj, 0, &ck);
            sj->vt->ungetChunk(sj, 1, &ck2);
        } else {
            code = MPV_CheckDelim(p);
            SJ_SplitChunk(&ck, p - ck.data, &ck, &ck2);
            sj->vt->putChunk(sj, 0, &ck);
            sj->vt->ungetChunk(sj, 1, &ck2);
            goto done;
        }
    }
    sj->vt->ungetChunk(sj, 1, &ck);
    code = 0;
done:
    return code;
}
