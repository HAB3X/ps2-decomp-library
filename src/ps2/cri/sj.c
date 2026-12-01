/* sj: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void SJ_SplitChunk(Range *a0, int a1, Range *a2, Range *a3){
    int c; int n;
    *a2 = *a0;
    a3->count = a2->count;
    c = a2->count;
    if (a1 < c) { a2->count = a1; c = a1; }
    a3->count -= c;
    if (a3->count == 0) { a3->base = 0; } else {
        n = a2->count; a3->base = a2->base + n;
    }
}

// cc: ee-gcc2.96 -O2 -G0
void sj_val_to_hexstr(int value, char *text)
{
    text[6] = sj_hex_digit[value & 15];
    value >>= 4;
    text[5] = sj_hex_digit[value & 15];
    value >>= 4;
    text[4] = sj_hex_digit[value & 15];
    value >>= 4;
    text[3] = sj_hex_digit[value & 15];
    value >>= 4;
    text[2] = sj_hex_digit[value & 15];
    value >>= 4;
    text[1] = sj_hex_digit[value & 15];
    value >>= 4;
    text[0] = sj_hex_digit[value & 15];
}

// cc: ee-gcc2.96 -O2 -G0
int sj_hexstr_to_val(char *s) {
    int v;

    v = D_003E8C08[s[0]];
    v = (v << 4) + D_003E8C08[s[1]];
    v = (v << 4) + D_003E8C08[s[2]];
    v = (v << 4) + D_003E8C08[s[3]];
    v = (v << 4) + D_003E8C08[s[4]];
    v = (v << 4) + D_003E8C08[s[5]];
    v = (v << 4) + D_003E8C08[s[6]];
    return v;
}

// cc: ee-gcc2.96 -O2 -G0
void SJ_MakeTag(SfdSjChunk *tag, const char *id)
{
    memset(tag->data, 0, tag->len);
    strncpy(tag->data, id, SJ_TAG_ID_LEN);
    sj_val_to_hexstr(tag->len - SJ_TAG_HDR_LEN, tag->data + SJ_TAG_LEN_OFS);
}

// cc: ee-gcc2.96 -O2 -G0
void SJ_GetTagContent(char *tag, struct TAG *out)
{
    out->p = tag + 0x10;
    out->val = sj_hexstr_to_val(tag + 8);
}

// cc: ee-gcc2.96 -O2 -G0
Sint8 *SJ_SearchTag(SJCK *ck, Sint8 *tag, Sint8 *endtag, SJTAG *tagck)
{
    Sint8 *p;
    Sint8 *end;

    tagck->data = 0;
    tagck->len = 0;
    end = ck->data + ck->len;
    p = ck->data;
    while (p < end) {
        if (func_003A5BD8(p, tag, 7) == 0) {
            SJ_GetTagContent(p, tagck);
            break;
        }
        if (endtag != 0 && func_003A5BD8(p, endtag, 7) == 0) {
            return 0;
        }
        p = p + sj_hexstr_to_val(p + 8) + 0x10;
    }
    if (p < end) {
        return p;
    }
    return 0;
}
