/* sfxzmv: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void sfxzmv_SetTagGrp(SfxZmvTagState *state)
{
    SjChunk input;
    SjChunk found;
    SjTagRec *header = &state->header;
    SjTagRec *frame = &state->frame;
    SjTagRec *source = &state->input;
    Sint8 *data = source->ck.data;

    if (data == 0) {
        header->ck.len = 0;
        header->set = SJ_TAG_SET;
        header->ck.data = 0;
        frame->set = SJ_TAG_SET;
        frame->ck.data = 0;
        frame->ck.len = 0;
        return;
    }
    input.data = data;
    input.len = source->ck.len;
    SJ_SearchTag(&input, D_0045A060, D_0045A068, &found);
    header->ck.data = found.data;
    header->ck.len = found.len;
    header->set = SJ_TAG_SET;
    SJ_SearchTag(&input, D_0045A070, D_0045A068, &found);
    frame->set = SJ_TAG_SET;
    frame->ck.data = found.data;
    frame->ck.len = found.len;
}

// cc: ee-gcc2.96 -O2 -G0
void sfxzmv_MakeOrgZ32TblByDirect(int unused, int lo, int hi, int *tbl)
{
    int i;

    if (hi == (int)0x80000000)
        hi = 0x7FFFFFFF;
    if (lo == (int)0x80000000)
        lo = 0x7FFFFFFF;
    for (i = 8; i >= 0; i--)
        tbl[i] = 0;
    for (i = 9; i < 17; i++)
        tbl[i] = lo;
    if (lo == hi) {
        for (i = 17; i < 224; i++)
            tbl[i] = lo;
    } else {
        for (i = 17; i < 224; i++)
            tbl[i] = (unsigned int)(hi - lo) / 207 * (i - 17) + lo;
    }
    for (i = 224; i < 240; i++)
        tbl[i] = hi;
    for (i = 240; i < 256; i++)
        tbl[i] = 0x7FFFFFFF;
}

// cc: ee-gcc2.96 -O2 -G0
void sfxzmv_MakeZ32TblFromOrgZ32(char *a0, int *src, int *dst) {
    float s = *(float *)(a0 + 0x40);
    int i;

    if (GetD003EE804_360720() == 1) {
        i = 0;
        do {
            dst[i] = (src[i] & 0x7FFFFF80) << 1;
            i++;
        } while (i < 0x100);
    } else {
        i = 0;
        do {
            int x;
            if (src[i] == 0) src[i] = 1;
            x = src[i];
            dst[i] = (unsigned int)(16777215.0f / (s * (float)(unsigned int)x / 2147483520.0f));
            i++;
        } while (i < 0x100);
    }
}

// cc: ee-gcc2.96 -O2 -G0
int sfxzmv_IsOkZclip(float zmin, float zmax) {
    int ok;
    ok = 1;
    if (zmax <= zmin) {
        ok = 0;
    }
    if ((zmax - zmin) < -14.0f) {
        ok = 0;
    }
    return ok;
}
