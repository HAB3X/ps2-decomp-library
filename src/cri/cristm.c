/* cristm: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
StmEnt *CriStm_allocEntry(void)
{
    StmEnt *e = 0;
    int i;

    for (i = 0; i < D_003E0708; i++) {
        e = &D_003E0768[i];
        if (e->used == 0) {
            break;
        }
    }
    if (i == D_003E0708) {
        return 0;
    }
    e->used = 1;
    return e;
}
