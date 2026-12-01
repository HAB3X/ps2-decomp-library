/* libipu: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.9-991111-01 -O2 -G0
void sceIpuStopDMA(sceIpuDmaEnv *env)
{
    setD4_CHCR(1);
    env->d4madr = *D4_MADR;
    env->d4tadr = *D4_TADR;
    env->d4qwc = *D4_QWC;
    env->d4chcr = *D4_CHCR;
    while (*IPU_CTRL & 0xF0) {}
    setD3_CHCR(0);
    env->d3madr = *D3_MADR;
    env->d3qwc = *D3_QWC;
    env->d3chcr = *D3_CHCR;
    env->ipubp = *IPU_BP;
    env->ipuctrl = *IPU_CTRL;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
void sceIpuRestartDMA(sceIpuDmaEnv *env)
{
    unsigned int bp = env->ipubp;
    int cmd = bp & 0x7F;
    int n = ((bp >> 16) & 3) + ((bp >> 8) & 0xF);
    int madr = env->d4madr - (n << 4);
    int qwc = env->d4qwc + n;

    if (env->d3madr != 0 && env->d3qwc != 0) {
        *D3_MADR = env->d3madr;
        *D3_QWC = env->d3qwc;
        setD3_CHCR(env->d3chcr | 0x100);
    }
    while (*IPU_CTRL < 0) {}
    *IPU_CMD = cmd;
    while (*IPU_CTRL < 0) {}
    if (madr != 0 && qwc != 0) {
        *D4_MADR = madr;
        *D4_TADR = env->d4tadr;
        *D4_QWC = qwc;
        setD4_CHCR(env->d4chcr | 0x100);
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
int sceIpuSync(int mode, unsigned short timeout)
{
    int r = 0;
    switch (mode) {
    case 0:
        while (*IPU_CTRL < 0) {}
        r = 0;
        break;
    case 1:
        r = (unsigned)*IPU_CTRL >> 31;
        break;
    }
    return r;
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
void sceIpuInit(void)
{
    setD4_CHCR(1);
    *IPU_CTRL = 0x40000000;
    while (*IPU_CTRL < 0) {}
    *IPU_CMD = 0;
    while (*IPU_CTRL < 0) {}
    *(volatile u128_ipu *)IPU_in_FIFO = ipuQuantMatrix.q[0];
    *(volatile u128_ipu *)IPU_in_FIFO = ipuQuantMatrix.q[1];
    *(volatile u128_ipu *)IPU_in_FIFO = ipuQuantMatrix.q[2];
    *(volatile u128_ipu *)IPU_in_FIFO = ipuQuantMatrix.q[3];
    *(volatile u128_ipu *)IPU_in_FIFO = ipuQuantMatrix.q[4];
    *(volatile u128_ipu *)IPU_in_FIFO = ipuQuantMatrix.q[4];
    *(volatile u128_ipu *)IPU_in_FIFO = ipuQuantMatrix.q[4];
    *(volatile u128_ipu *)IPU_in_FIFO = ipuQuantMatrix.q[4];
    *IPU_CMD = 0x50000000;
    while (*IPU_CTRL < 0) {}
    *IPU_CMD = 0x58000000;
    while (*IPU_CTRL < 0) {}
    *(volatile u128_ipu *)IPU_in_FIFO = ipuColorTable.q[0];
    *(volatile u128_ipu *)IPU_in_FIFO = ipuColorTable.q[1];
    *IPU_CMD = 0x60000000;
    while (*IPU_CTRL < 0) {}
    *IPU_CMD = 0x90000000;
    while (*IPU_CTRL < 0) {}
    *IPU_CTRL = 0x40000000;
    while (*IPU_CTRL < 0) {}
    *IPU_CMD = 0;
    while (*IPU_CTRL < 0) {}
}
