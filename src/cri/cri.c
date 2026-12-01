/* cri: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void cri_InitEntryPool(int n, int work, unsigned int size)
{
    /* barrier: keeps the tag load after the prologue saves, as retail has it */
    do { } while (0);
    if (D_0045A514 != 4) {
        while (1) {
            ((void (*)(void))(unsigned int)-1)();
        }
    }
    D_0076A588 = D_0045A478;
    func_0036D7C0();
    func_0036DCE8();
    m2vlib_InitWork(n, work, size);
    m2vlib_InitObjTbl();
}
