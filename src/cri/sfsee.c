/* sfsee: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
int sfsee_IsAudioAnalyzing(int a0, int a1, int a2) {
    int s0;
    int s1;
    int s2;
    int r;
    int v0;

    s2 = a1;
    s1 = a2;
    r = Obj35C0_IsIndexedSet_1F3C_C380(a0, 3);
    s0 = a0;
    if (r) {
        r = GetArrayElemA0C_35A1C8(s0, 6);
        if (r == 1) {
            *(int*)s1 = r;
            v0 = *(int*)s2;
            return ((unsigned int)v0 < 1u);
        }
    }
    *(int*)s1 = 0;
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int sfsee_IsVideoAnalyzing(void *a0, int *a1, int *a2) {
    int *s2;
    void *s0;
    int *s1;
    int v1;
    int v0;
    s2 = a1;
    s0 = a0;
    s1 = a2;
    if (!Obj35C0_IsIndexedSet_1F3C_C380(s0, 2)) {
        goto fail;
    }
    v1 = GetArrayElemA0C_35A1C8(s0, 5);
    if (v1 != 1) {
        goto fail;
    }
    *s1 = v1;
    v0 = !(*s2);
    goto done;
fail:
    *s1 = 0;
    v0 = 0;
done:
    return v0;
}
