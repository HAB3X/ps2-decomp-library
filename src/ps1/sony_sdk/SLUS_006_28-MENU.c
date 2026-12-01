/* SLUS_006_28-MENU: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: psyq-4.5
void MDEC_rest(int option)
{
    switch (option) {
    case 0:
        *D_80197878 = 0x80000000;
        *D_8019784C = 0;
        *D_80197858 = 0;
        *D_80197878 = 0x60000000;
        func_80196F8C(D_80197734, 32);
        func_80196F8C(D_801977B8, 32);
        break;
    case 1:
        *D_80197878 = 0x80000000;
        *D_8019784C = 0;
        *D_80197858 = 0;
        *D_80197858;
        *D_80197878 = 0x60000000;
        break;
    default:
        printf(D_8019605C, option);
        break;
    }
}

// cc: psyq-4.5
void func_80196F8C(u_long *adr, int size)
{
    MDEC_in_sync();
    *D_8019787C |= 0x88;
    *D_80197844 = (u_long)(adr + 1);
    *D_80197848 = (((u_long)size >> 5) << 16) | 0x20;
    *D_80197874 = *adr;
    *D_8019784C = 0x01000201;
}

// cc: psyq-4.5
void func_8019701C(u_long *adr, int size)
{
    MDEC_out_sync();
    *D_8019787C |= 0x88;
    *D_80197858 = 0;
    *D_80197850 = (u_long)adr;
    *D_80197854 = (((u_long)size >> 5) << 16) | 0x20;
    *D_80197858 = 0x01000200;
}

// cc: psyq-4.5
u_long func_801971D0(void)
{
    return *D_80197878;
}

// cc: psyq-4.5
int func_801971E8(char *s)
{
    u_long st;

    printf(D_801960F8, s);
    st = *D_80197878;
    printf(D_80196098, (*D_8019784C >> 24) & 1, (*D_80197858 >> 24) & 1,
                  *D_80197844, *D_80197850);
    printf(D_801960C0, ~st >> 31, (st >> 30) & 1, (st >> 29) & 1,
                  (st >> 28) & 1, (st >> 27) & 1, (st >> 25) & 1, (st >> 23) & 1);
    *D_80197878 = 0x80000000;
    *D_8019784C = 0;
    *D_80197858 = 0;
    *D_80197858;
    *D_80197878 = 0x60000000;
    return 0;
}
