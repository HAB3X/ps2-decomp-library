/* mwsflib: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
int mwsflib_SetDefCond(float *p)
{
    Obj0000_Call_00359EC0_Field_3C(0, 0x1B, (int)*p);
    return Obj0000_Call_00359EC0_Field_3C(0, 7, 1);
}

// cc: ee-gcc2.96 -O2 -G0
void MWSFLIB_SetSeekFlg(int flag)
{
    MWSFLIB_GetLibWorkPtr()->workFlag = flag;
}
