/* sftrnhn: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void SftrnHn_init(SftrnHn *hn)
{
    func_003A52F0(hn, 0, SFTRN_HN_SIZE);
    hn->used = 1;
    hn->unk04 = 0;
    hn->unk08 = 0;
    hn->one0C = 1;
    hn->cnt10 = 10;
    func_0035C480((char *)hn);
    hn->pos108 = 0;
    hn->unk110 = 1;
    hn->unk118 = 0;
    hn->unk120 = 1;
    hn->unk128 = 0;
    hn->unk130 = 1;
    hn->id138 = 0x412B;
    hn->usecA = SFTRN_USEC_SEC;
    hn->usec148 = 200000;
    hn->usecB = SFTRN_USEC_SEC;
    hn->unk158 = 0;
    hn->usecC = SFTRN_USEC_SEC;
    hn->unk168 = 0;
    hn->usec170 = SFTRN_USEC_SEC;
    hn->unk178 = -1;
    hn->unk180 = 0;
    hn->unk188 = 0;
    hn->unk190[0] = 0;
    hn->unk190[1] = 0;
    hn->unk190[2] = 0;
    hn->unk190[3] = 0;
    hn->unk190[4] = 0;
    hn->unk190[5] = 0;
    hn->unk190[6] = 0;
    hn->unk190[7] = 0;
    hn->unk190[8] = 0;
    hn->unk190[9] = 0;
    hn->unk1B8 = 0;
    sftst_DebInit();
}
