/* ps2rna: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void PS2RNA_SetupVoice(int a, int b)
{
    int n;

    if (a < 0) {
        func_003260C8(D_00455398, a);
        return;
    }
    if (b < 0) {
        func_003260C8(D_004553C8, b);
        return;
    }
    n = a * 2 + b;
    if (n > 32) {
        func_003260C8(D_004553F8, 32);
        return;
    }
    D_003E0708 = n;
    D_003E0730 = a;
    D_003E0734 = b;
    D_003E070C = n * 0x4100;
    D_003E0710 = 1;
}

// cc: ee-gcc2.96 -O2 -G0
void ps2rna_finish_psj(void)
{
    StmEnt *e;
    void *p;
    int i;

    for (i = 0; i < D_003E0708; i++) {
        e = &D_003E0768[i];
        p = e->f4;
        if (p != 0) {
            SJRMT_Destroy(p);
        }
        if (e->obj != 0) {
            e->obj->vt->destroy(e->obj);
        }
        if (e->sjx != 0) {
            SJX_Destroy(e->sjx);
        }
        func_003A52F0(&D_003E0768[i], 0, sizeof(StmEnt));
    }
    if (D_003E071C == 1) {
        Tramp_sceSifFreeSysMemory_3B5A50(D_003E0714);
        D_003E0714 = 0;
        D_003E071C = 0;
    }
}

// cc: ee-gcc2.96 -O2 -G0
void ps2rna_rcvcbf(int a, int *p) {
    int n;
    if (p == 0) { for (;;) { } }
    n = *p;
    if (n > 0) { do { n--; } while (n != 0); }
}
