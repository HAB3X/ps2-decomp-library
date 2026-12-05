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

// cc: ee-gcc2.9-991111 -O2 -G0 -g3
s32 _fs_init = 0;
s32 _fs_semid = -1;
s32 _fs_iob_semid = -1;
s32 _fs_fsq_semid = -1;
_sceFsIob _iob[32];
volatile s32 _sceFs_q[32] = {
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1
};
sceSifClientData _cd;
_sceFsData _send_data __attribute__((aligned (64)));
s32 _rcv_data_rpc __attribute__((aligned (64)));

#define	SCE_EVERSIONMISS	0x10004
#define	EAGAIN 11	/* No more processes */
#define UNCACHED(p) (((unsigned int)p | 0x20000000))
#define	EBADF 9		/* Bad file number */

int sceLseek(int fd, int offset, int how) {
	_sceFsLseekData *ld;
	int ret_lseek;
	int ret1;
	int i;
	int flag;
	_sceFsIob *io;
	int ret;
	SemaParam sparam;
	int semaid;

    ld = &_send_data.lSeekData;
    
    io = get_iob(fd);
    _sceFsWaitS(0x4);
    if (_fs_init == 0x0) {
        _sceFsSigSema();
        return -0x1; // errno.h says this would be "Not super-user" but that doesn't make sense
    }
    
    if ((io == NULL) || (io->i_flag == 0x0)) {
        _sceFsSigSema();
        return -EBADF;
    }
    
    flag = io->i_flag;
    ld->fd = io->i_fd;
    ld->offset = offset;
    ld->how = how;
    ld->ee_fds = io - _iob;
    sparam.maxCount = 0x1;
    sparam.initCount = 0x0;
    sparam.option = 0x0;
    semaid = CreateSema(&sparam);
    ld->ee_semid = semaid;
    ld->ee_retadr = &ret_lseek;
    ld->ee_retsiz = sizeof(ret_lseek);
        
    if ((flag & 0x8000) != 0x0) {
        WaitSema(_fs_fsq_semid);
        for (i = 0; i < 32; i++) {
            if (_sceFs_q[i] == -1) {
                _sceFs_q[i] = ld->ee_semid;
                ld->ee_semid = -ld->ee_semid;
                break;
            }
        }
        SignalSema(_fs_fsq_semid);
    }
    
    ret = sceSifCallRpc(&_cd, 0x4, 0x0, &_send_data, sizeof(_sceFsLseekData), &_rcv_data_rpc, 0x4, NULL, NULL);
    if (ret < 0x0) {
        DeleteSema(semaid);
        _sceFsSigSema();
        return -EAGAIN;
    }
   
    ret = *(u32*)UNCACHED(&_rcv_data_rpc);
    _sceFsSigSema();
    if (ret == 0x0) {
        DeleteSema(semaid);
        return -EAGAIN;
    }

    if ((flag & 0x8000) != 0x0) {
        DeleteSema(semaid);
        return 0; // SCE_OK
    } 
    
    WaitSema(semaid);
    DeleteSema(semaid);
    return ret_lseek;
}

// cc: ee-gcc2.9-991111 -G0 -g3 -O2
typedef struct _FsPoff_Data {
    void* fun;
    void* addr;
    s32 pad[14];
} _FsPoff_Data;

typedef struct {
	void (*sceFsPoffCbfunc)(/* parameters unknown */);
	void *sceFsPoffCbdata;
} _sceFsPoffData;

// static _FsPoff_Data _sif_FsPoff_Data;
_sceFsPoffData _sif_FsPoff_Data;
s32 _fs_init = 0;

int* scePowerOffHandler(void* func, void* addr)
{
    int *ret;
	_sceFsPoffData *pd;

    pd = &_sif_FsPoff_Data;
    _sceFsWaitS(0x1b);
    if (_fs_init == 0x0) {
        sceFsInit();
    }
    DIntr();
    ret = _sif_FsPoff_Data.sceFsPoffCbfunc;
    pd->sceFsPoffCbdata = addr;
    pd->sceFsPoffCbfunc = func;
    EIntr();
    _sceFsSigSema();
    return ret;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
/* graphics/graph3d/sce_pp3.h - scePP13_Sync */

// libgraph.h
int sceGsSwapDBuff(sceGsDBuff *db, int id);
void sceGsSetHalfOffset(sceGsDrawEnv1 *draw, short centerx, short centery, short halfoff);
int sceGsSyncPath(int mode, u_short timeout);
int sceGsSyncV(int mode);

// ee/kernel.h
void FlushCache(int);

// ee/registers.h
#define REG_RCNT0_COUNT     (volatile u_int *)0x10000000
#define REG_RCNT0_MODE      (volatile u_int *)0x10000010
#define REG_RCNT1_COUNT     (volatile u_int *)0x10000800
#define REG_RCNT1_MODE      (volatile u_int *)0x10000810

// /usr/local/sce/ee/gcc/src/newlib/libc/stdio/printf.c
int printf(const char *fmt, ...);

/* bss 3fb3f0 */ /*static*/ extern sceGsDBuff db;

/* sdata 356c54 */ /*static*/ extern int fr;
/* sdata 356c58 */ /*static*/ extern int count;
/* sdata 356c5c */ /*static*/ extern int odev;

/* 00171df8 000000d8 */ void scePP13_Sync()
{
	// /* sdata 356c54 */ static int fr;
	// /* sdata 356c58 */ static int count;
	// /* sdata 356c5c */ static int odev;

    if (count < *REG_RCNT1_COUNT)
    {
        count = *REG_RCNT1_COUNT;
    }

    if (count > 220 || (fr & 0xff) == 0)
    {
        printf("count=%3d\n", count);
        count = 0;
    }

    sceGsSyncPath(0, 0);

    fr++;

    odev = !sceGsSyncV(0);

    *REG_RCNT1_COUNT = 0;

    sceGsSetHalfOffset(fr & 1 ? &db.draw1 : &db.draw0, 2048, 2048, odev);
    FlushCache(0);
    sceGsSwapDBuff(&db, fr);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
/* graphics/graph3d/sce_pp3.h - scePP1_Disp */

/* 00172038 00000008 */ int scePP1_Disp(/* a0 4 */ u_int mode)
{
    return 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
/* graphics/graph3d/sce_pp3.h - scePP1_End */

/* 00172048 00000008 */ int scePP1_End(/* a0 4 */ u_int mode)
{
    return 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
/* graphics/graph3d/sce_pp3.h - scePP1_Init */

/* 00172040 00000008 */ int scePP1_Init(/* a0 4 */ u_int mode)
{
    return 0;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
/* graphics/graph3d/sce_pp3.h - scePP1_Kick */

// libdma.h
void sceDmaSend(sceDmaChan *d, void *tag);
sceDmaChan *sceDmaGetChan(int id);

/* 00171ed0 0000003c */ void scePP1_Kick(/* s0 16 */ void *addr)
{
	/* v0 2 */ sceDmaChan *chVif1;

    chVif1 = sceDmaGetChan(1);

    chVif1->chcr.TTE = 1;

    sceDmaSend(chVif1, addr);
}
