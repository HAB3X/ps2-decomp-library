/* libdma: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.9-991111 -O2
int func_00102678(void)
{
    int resumed = 0;

    switch (func_00102748()) {
    case 1:
    case 2:
    case 3:
        resumed = 1;
        func_00102788(func_00102798());
        break;
    }
    return resumed;
}

// cc: ee-gcc2.9-991111 -O2
int func_00102678(void)
{
    int resumed = 0;

    switch (func_00102748()) {
    case 1:
    case 2:
    case 3:
        resumed = 1;
        func_00102788(func_00102798());
        break;
    }
    return resumed;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
static void WatchDma(sceDmaChan *d, unsigned int addr, int limit)
{
    int n = limit ? limit : 0x1000000;

    while (*(volatile unsigned int *)&d->madr < addr) {
        if (--n < 0) {
            scePrintf("libdma: sync timeout\n");
            sceDmaPause(d);
        }
    }
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
sceDmaEnv *sceDmaGetEnv(sceDmaEnv *env)
{
    *env = sceDmaCurrentEnv;
    return env;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void sceDmaSendI(sceDmaChan *d, void *addr, int qwc)
{
    unsigned int madr = CheckAddress((unsigned int)addr);

    WaitDma(d);
    if (d->madr != 0xffffffff) {
        d->madr = madr;
    }
    d->qwc = qwc;
    d->chcr.f.MOD = 2;
    d->chcr.f.DIR = 1;
    d->chcr.f.STR = 1;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void sceDmaRecv(sceDmaChan *d)
{
    WaitDma(d);
    d->qwc = 0;
    d->chcr.f.MOD = 1;
    d->chcr.f.DIR = 0;
    d->chcr.f.STR = 1;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void sceDmaRecvI(sceDmaChan *d, void *addr, int qwc)
{
    unsigned int madr = CheckAddress((unsigned int)addr);

    WaitDma(d);
    if (d->madr != 0xffffffff) {
        d->madr = madr;
    }
    d->qwc = qwc;
    d->chcr.f.MOD = 2;
    d->chcr.f.DIR = 0;
    d->chcr.f.STR = 1;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int sceDmaWatch(sceDmaChan *d, unsigned int addr, int mode, int limit)
{
    if (mode == 1) {
        return d->madr < addr;
    }
    WatchDma(d, addr, limit);
    return 0;
}
