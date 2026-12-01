/* misc: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -G0 -O2
//#include "version.h"
static unsigned char __ps2_libinfo__[] = {
    'P','s','I','I',
    'l','i','b','c','h','e','c','k',
    '1','0','0','0'
};

/* in ck.obj */
extern unsigned char ck_obj[];
extern unsigned char ck_obj_end[];

int sceChk01(u_int *stat)
{
    sceSifDmaData sdd;
    int size;
    int ret;
    void *iopBuf;
    int did;

    *stat = 0;
    ret = -1;

    size = (((u_int)ck_obj_end - (u_int)ck_obj) + 0xF) & 0xFFFFFFF0;
    iopBuf = sceSifAllocIopHeap(size);

    if (iopBuf != NULL) {
        sdd.data = (u_int)ck_obj;
        sdd.addr = (u_int)iopBuf;
        sdd.size = size;
        sdd.mode = 0;
        do {
            did = sceSifSetDma(&sdd, 1);
        } while (did == 0);
        while (sceSifDmaStat((u_int)did) >= 0);

        ret = sceSifLoadStartModuleBuffer(iopBuf, 0, NULL, (int *)stat);
        *stat &= 0xFFFFFFFC;
        sceSifFreeIopHeap(iopBuf);
    }
    return ret;
}
