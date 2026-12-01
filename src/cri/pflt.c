/* pflt: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void pflt_destroy(PredictFilt *entry)
{
    if (entry != 0) {
        entry->used = 0;
        memset(entry, 0, sizeof(PredictFilt));
    }
}

// cc: ee-gcc2.96 -O2 -G0
void pflt_calc_coef(PredictFilt *f, int id, int arg)
{
    short first;
    short second;

    ADX_GetCoefficient((short)id, arg, &first, &second);  /* the encoder passes the cutoff as a 16-bit value */
    pflt_set_coef(f, first, second);
    iirflt_set_coef(f->iflt, first, second);
}
