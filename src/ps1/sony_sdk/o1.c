/* o1: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: gcc2.7.2
void CdResetDrive(void) {
    char* ptr_temp;
    char* d0_temp;
    volatile unsigned char* d2_temp;
    *D_8006BF60 = 1;
    if (*D_8006BF6C & 7) {
        do {
            *D_8006BF60 = 1;
            *D_8006BF6C = 7;
            *D_8006BF68 = 7;
        } while (*D_8006BF6C & 7);
    }
    d0_temp = &D_8006BF78.d0;
    d2_temp = &D_8006BF78.d2;
    *d2_temp = 0;
    D_8006BF78.d1 = *d2_temp;
    ptr_temp = D_8006BF60;
    *d0_temp = 2;
    *ptr_temp = 0;
    *D_8006BF6C = 0;
    *D_8006BF70 = 0x1325;
}
