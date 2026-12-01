/* sfxz: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void SFXZ_SetTagInf(SfxZmvTagState *state, Sint8 *data, Sint32 len)
{
    SjTagRec *input;

    input = &state->input;
    input->set = SJ_TAG_SET;
    input->ck.data = data;
    input->ck.len = len;
    sfxzmv_SetTagGrp(state);
}

// cc: ee-gcc2.96 -O2 -G0
int SFXZ_IsSetZclip(SfxZHn *zhn) {
    float a = zhn->zmin;
    float b = zhn->zmax;
    int nonzero = 1;
    if (a == 0.0f && b == 0.0f) {
        nonzero = 0;
    }
    return nonzero;
}
