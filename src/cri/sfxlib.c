/* sfxlib: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void SFXLIB_Error(void *a, void *b, void *s)
{
    E *e;
    void (*fn)(void *arg, void *s);
    void *arg;

    e = &D_003EE340;
    e->count++;
    fn = e->fn;
    arg = e->arg;
    if (fn != 0) {
        fn(arg, s);
    }
}
