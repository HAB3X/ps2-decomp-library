/* obj0000: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void Obj0000_Memset_Backward_366B80(char *a0, int a1, unsigned int a2) {
    signed char c = (signed char)a1;
    unsigned int rem = a2 & 0xF;
    a0 += a2;  /* advance a0 BEFORE the if check (always executes = in delay slot) */
    if (rem) {
        do {
            --a0;
            *a0 = c;
        } while (--rem);
    }
    a2 >>= 4;
    if (a2) {
        do {
            --a0; --a2;
            *a0 = c;
            --a0; *a0 = c;
            --a0; *a0 = c;
            --a0; *a0 = c;
            --a0; *a0 = c;
            --a0; *a0 = c;
            --a0; *a0 = c;
            --a0; *a0 = c;
            --a0; *a0 = c;
            --a0; *a0 = c;
            --a0; *a0 = c;
            --a0; *a0 = c;
            --a0; *a0 = c;
            --a0; *a0 = c;
            --a0; *a0 = c;
            --a0;
            *a0 = c;
        } while (a2);
    }
}

// cc: ee-gcc2.96 -O2 -G0
int Obj0000_Call_Vtbl6_Vtbl8_Field_1_0034C680(ObjVT *obj, int a1, int a2) {
    int local[2];
    int s1 = (unsigned int)a1 < 1U;
    ((void (*)(ObjVT *, int, int, int *))obj->vtbl[6])(obj, a1, a2, local);
    ((void (*)(ObjVT *, int, int *))obj->vtbl[8])(obj, s1, local);
    return local[1];
}

// cc: ee-gcc2.96 -O2 -G0
int Obj0000_Check_D_0045A460_Magic_And_D_0045A470_Val(void)
{
    if (D_0045A460 != (int)0x5A5A5A5A) {
        return func_00369F20(0, 0xFF03FF02U);
    }
    if (D_0045A470 != 4) {
        while (1) {
            ((void(*)(void))(unsigned int)-1)();
        }
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int Obj0000_Call_Vtbl6_Vtbl8_Field_1_0034C680(ObjVT *obj, int a1, int a2) {
    int local[2];
    int s1 = (unsigned int)a1 < 1U;
    ((void (*)(ObjVT *, int, int, int *))obj->vtbl[6])(obj, a1, a2, local);
    ((void (*)(ObjVT *, int, int *))obj->vtbl[8])(obj, s1, local);
    return local[1];
}
