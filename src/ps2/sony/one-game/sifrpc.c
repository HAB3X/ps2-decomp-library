/* sifrpc: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -G0
extern s32 _sceSifInitCheck;
void sceSifExitCmd(void);
void sceSifExitRpc(void)
{
    sceSifExitCmd();
    _sceSifInitCheck = 0;
}

// cc: ee-gcc2.9-991111-01 -G0 -O2 -Wall -fsigned-char -fno-strict-aliasing
/* ZONE OF THE ENDERS (Oct.2000) */

int sif_check_status(unsigned int id)
{
    return sceSifDmaStat(id);
}

// cc: iop-gcc2.8.1 -G0 -O2 -Wall -fsigned-char
/* ZONE OF THE ENDERS (Oct.2000) */

int sif_check_status(unsigned int id)
{
    int ret;
    int oldstat;

    CpuSuspendIntr(&oldstat);
    ret = sceSifDmaStat(id);
    CpuResumeIntr(oldstat);

    return ret;
}

// cc: iop-gcc2.8.1 -Wall -O2 -G0
int sif_check_status(unsigned int id)
{
    int intr;
    int status;

    CpuSuspendIntr(&intr);
    status = sceSifDmaStat(id);
    CpuResumeIntr(intr);
    return status;
}

// cc: ee-gcc2.9-991111-01 -G0 -O2 -Wall -fsigned-char
/* ZONE OF THE ENDERS (Oct.2000) */

void *sif_rv_get_queue(void);
unsigned int sif_rv_call_func(unsigned int pos, unsigned int opt, void *packet);

typedef struct {
    u_int index;
    void *dst;
    void *src;
    u_int size;
} RV_PACKET;

typedef struct {
    sceSifCmdHdr chdr;
    RV_PACKET packet;
} RV_CMD;

void *sif_get_mem(void *dst, void *src, unsigned int size)
{
    RV_PACKET *queue;

    queue = sif_rv_get_queue();
    if (queue != NULL) {
        queue->dst = dst;
        queue->src = src;
        queue->size = size;
        sif_rv_call_func(0, 1, (void *)queue);
    }
    return queue;
}

// cc: iop-gcc2.8.1 -G0 -O2 -Wall -fsigned-char
/* ZONE OF THE ENDERS (Oct.2000) */

typedef struct {
    u_int index;
    void *dst;
    void *src;
    u_int size;
} RV_PACKET;

typedef struct {
    sceSifCmdHdr chdr;
    RV_PACKET packet;
} RV_CMD;

//static int init_flag = 0;
//static RV_PACKET SIF_RV_Queue[8] __attribute__((aligned(64)));
//static int SIF_RV_Queue_id;

void *sif_rv_get_queue(void);
unsigned int sif_rv_call_func(unsigned int pos, unsigned int opt, void *packet);

void *sif_get_mem(void *dst, void *src, unsigned int size)
{
    RV_PACKET *queue;

    queue = sif_rv_get_queue();
    if (queue != NULL) {
        queue->dst = dst;
        queue->src = src;
        queue->size = size;
        sif_rv_call_func(0, 1, (void *)queue);
    }
    return queue;
}

// cc: iop-gcc2.8.1 -Wall -O2 -G0
void sif_rv_call_func(int, int, void *);
void * sif_rv_get_queue(void);

void * sif_get_mem(int arg0, int arg1, int arg2)
{
    int *queue;

    queue = sif_rv_get_queue();
    if (queue)
    {
        queue[1] = arg0;
        queue[2] = arg1;
        queue[3] = arg2;
        sif_rv_call_func(0, 1, queue);
    }

    return queue;
}

// cc: iop-gcc2.8.1 -Wall -O2 -G0
extern int SIF_RV_Queue[8][4];
extern int SIF_RV_Queue_id;
extern int init_flag_0;

void rv_man_callback(void *, void *);

int sif_set_callback_func(int, void *, void *);

int sif_init_rv_man(void)
{
    int i;

    if (init_flag_0)
    {
        return 0;
    }
        
    init_flag_0 = 1;

    for (i = 0; i < 8; i++)
    {
        SIF_RV_Queue[i][0] = 0;
    }

    SIF_RV_Queue_id = 1;
    sif_set_callback_func(0, rv_man_callback, SIF_RV_Queue);

    return 0;
}

// cc: ee-gcc2.9-991111-01 -G0 -O2 -Wall -fsigned-char
/* ZONE OF THE ENDERS (Oct.2000) */

unsigned int sif_send_packet_and_data(unsigned int pos, unsigned int opt, void *cp, int ps, void *dst, void *src, int size);
unsigned int i_sif_send_packet_and_data(unsigned int pos, unsigned int opt, void *cp, int ps, void *dst, void *src, int size);

typedef struct {
    u_int index;
    void *dst;
    void *src;
    u_int size;
} RV_PACKET;

typedef struct {
    sceSifCmdHdr chdr;
    RV_PACKET packet;
} RV_CMD;

static int init_flag = 0;
static RV_PACKET SIF_RV_Queue[8] __attribute__((aligned(64)));
static int SIF_RV_Queue_id;

unsigned int sif_rv_call_func(unsigned int pos, unsigned int opt, void *packet)
{
    RV_PACKET *pkt;

    pkt = packet;
    return sif_send_packet_and_data(pos, opt, pkt, sizeof(*pkt), NULL, NULL, 0);
}

// cc: iop-gcc2.8.1 -G0 -O2 -Wall -fsigned-char
/* ZONE OF THE ENDERS (Oct.2000) */

typedef struct {
    u_int index;
    void *dst;
    void *src;
    u_int size;
} RV_PACKET;

typedef struct {
    sceSifCmdHdr chdr;
    RV_PACKET packet;
} RV_CMD;

//static int init_flag = 0;
//static RV_PACKET SIF_RV_Queue[8] __attribute__((aligned(64)));
//static int SIF_RV_Queue_id;

unsigned int sif_send_packet_and_data(unsigned int pos, unsigned int opt, void *cp, int ps, void *dst, void *src, int size);
unsigned int i_sif_send_packet_and_data(unsigned int pos, unsigned int opt, void *cp, int ps, void *dst, void *src, int size);

unsigned int sif_rv_call_func(unsigned int pos, unsigned int opt, void *packet)
{
    RV_PACKET *pkt;

    pkt = packet;
    return sif_send_packet_and_data(pos, opt, pkt, sizeof(*pkt), NULL, NULL, 0);
}

// cc: iop-gcc2.8.1 -Wall -O2 -G0
void sif_send_packet_and_data(int, int, void *, int, void *, void *, int); 

void sif_rv_call_func(int pos, int cmd, void *data)
{
    sif_send_packet_and_data(pos, cmd, data, 16, NULL, NULL, 0);
}

// cc: iop-gcc2.8.1 -Wall -O2 -G0
extern int SIF_RV_Queue[8][4];
extern int SIF_RV_Queue_id;

void *sif_rv_get_queue(void)
{
    int *queue;
    int i;

    queue = (int *)SIF_RV_Queue;
    for (i = 8; i > 0; i--)
    {
        if (queue[0] == 0)
        {
            queue[0] = SIF_RV_Queue_id;
            SIF_RV_Queue_id = (queue[0] + 1) & 0x7FFFFFFF;

            if (SIF_RV_Queue_id == 0)
            {
                SIF_RV_Queue_id = 1;
            }
        
            return queue;
        }

        queue += 4;
    }

    return NULL;
}

// cc: ee-gcc2.9-991111-01 -G0 -O2 -Wall -fsigned-char
/* ZONE OF THE ENDERS (Oct.2000) */

typedef struct {
    u_int index;
    void *dst;
    void *src;
    u_int size;
} RV_PACKET;

typedef struct {
    sceSifCmdHdr chdr;
    RV_PACKET packet;
} RV_CMD;

void sif_rv_release_queue(void *packet)
{
    RV_PACKET *pkt;

    pkt = packet;
    pkt->index = 0;
}

// cc: iop-gcc2.8.1 -G0 -O2 -Wall -fsigned-char
/* ZONE OF THE ENDERS (Oct.2000) */

typedef struct {
    u_int index;
    void *dst;
    void *src;
    u_int size;
} RV_PACKET;

typedef struct {
    sceSifCmdHdr chdr;
    RV_PACKET packet;
} RV_CMD;

//static int init_flag = 0;
//static RV_PACKET SIF_RV_Queue[8] __attribute__((aligned(64)));
//static int SIF_RV_Queue_id;

void sif_rv_release_queue(void *packet)
{
    RV_PACKET *pkt;

    pkt = packet;
    pkt->index = 0;
}

// cc: iop-gcc2.8.1 -Wall -O2 -G0
void sif_rv_release_queue(int *data)
{
    data[0] = 0;
}

// cc: ee-gcc2.9-991111-01 -G0 -O2 -Wall -fsigned-char
/* ZONE OF THE ENDERS (Oct.2000) */

unsigned int sif_send_packet_and_data(unsigned int pos, unsigned int opt, void *cp, int ps, void *dst, void *src, int size);
unsigned int i_sif_send_packet_and_data(unsigned int pos, unsigned int opt, void *cp, int ps, void *dst, void *src, int size);

typedef struct {
    u_int index;
    void *dst;
    void *src;
    u_int size;
} RV_PACKET;

typedef struct {
    sceSifCmdHdr chdr;
    RV_PACKET packet;
} RV_CMD;

static int init_flag = 0;
static RV_PACKET SIF_RV_Queue[8] __attribute__((aligned(64)));
static int SIF_RV_Queue_id;

unsigned int sif_rv_return_value(void *packet)
{
    RV_PACKET *pkt;

    pkt = packet;
    pkt->index |= 0x80000000;
    return sif_send_packet_and_data(0, 0, pkt, sizeof(*pkt), NULL, NULL, 0);
}

// cc: ee-gcc2.96 -G0 -Wall -Wextra -fno-strict-aliasing -g0 -O2
typedef struct {
    unsigned int psize:8;
    unsigned int dsize:24;
    unsigned int daddr;
    unsigned int fcode;
	unsigned int opt;
} sceSifCmdHdr;

typedef struct {
    unsigned int index;
    void *dst;
    void *src;
    unsigned int size;
} RV_PACKET;

typedef struct {
    sceSifCmdHdr chdr;
    RV_PACKET body;
} RV_DATA;

u_int sif_send_packet_and_data(u_int pos, u_int type, void *cp, int ps, void *dst, void *src, int size);

void sif_rv_return_value(RV_PACKET *packet)
{
    packet->index |= 0x80000000;
    sif_send_packet_and_data(0, 0, packet, sizeof(*packet), NULL, NULL, 0);
}

// cc: iop-gcc2.8.1 -G0 -O2 -Wall -fsigned-char
/* ZONE OF THE ENDERS (Oct.2000) */

typedef struct {
    u_int index;
    void *dst;
    void *src;
    u_int size;
} RV_PACKET;

typedef struct {
    sceSifCmdHdr chdr;
    RV_PACKET packet;
} RV_CMD;

//static int init_flag = 0;
//static RV_PACKET SIF_RV_Queue[8] __attribute__((aligned(64)));
//static int SIF_RV_Queue_id;

unsigned int sif_send_packet_and_data(unsigned int pos, unsigned int opt, void *cp, int ps, void *dst, void *src, int size);
unsigned int i_sif_send_packet_and_data(unsigned int pos, unsigned int opt, void *cp, int ps, void *dst, void *src, int size);

unsigned int sif_rv_return_value(void *packet)
{
    RV_PACKET *pkt;

    pkt = packet;
    pkt->index |= 0x80000000;
    return sif_send_packet_and_data(0, 0, pkt, sizeof(*pkt), NULL, NULL, 0);
}

// cc: iop-gcc2.8.1 -Wall -O2 -G0
void sif_send_packet_and_data(int, int, void *, int, void *, void *, int); 

void sif_rv_return_value(int *data)
{
    data[0] |= 0x80000000;
    sif_send_packet_and_data(0, 0, data, 16, NULL, NULL, 0);
}

// cc: ee-gcc2.9-991111-01 -G0 -O2 -fsigned-char -Wall
/* ZONE OF THE ENDERS (Oct.2000) */

int sif_send_direct(unsigned int pos, unsigned int type, void *cp, int ps, void *dest, void *src, int size)
{
    sceSifCmdHdr *cmd;

    cmd = cp;
    cmd->opt = type;
    return sceSifSendCmd(pos, cmd, ps, src, dest, size);
}

// cc: ee-gcc2.9-991111-01 -G0 -O2 -fsigned-char -Wall -fno-strict-aliasing
/* ZONE OF THE ENDERS (Oct.2000) */

unsigned int sif_send_direct(unsigned int pos, unsigned int opt, void *cp, int ps, void *dest, void *src, int size)
{
    sceSifCmdHdr *cmd;

    cmd = cp;
    cmd->opt = opt;
    return sceSifSendCmd(pos, cmd, ps, src, dest, size);
}

// cc: ee-gcc2.96 -G0 -Wall -fno-strict-aliasing -g0 -O2
typedef struct {
    unsigned int psize:8;
    unsigned int dsize:24;
    unsigned int daddr;
    unsigned int fcode;
	unsigned int opt;
} sceSifCmdHdr;

unsigned int sceSifSendCmd(unsigned int, void *, int, void *, void *, int);

void sif_send_direct(unsigned int pos, int opt, sceSifCmdHdr *cp, int ps, void *dst, void *src, int size)
{
    cp->opt = opt;
    sceSifSendCmd(pos, cp, ps, src, dst, size);
}

// cc: iop-gcc2.8.1 -G0 -O2 -Wall -fsigned-char
/* ZONE OF THE ENDERS (Oct.2000) */

unsigned int sif_send_direct(unsigned int pos, unsigned int opt, void *cp, int ps, void *dst, void *src, int size)
{
    sceSifCmdHdr *cmd;

    cmd = cp;
    cmd->opt = opt;
    return sceSifSendCmd(pos, cmd, ps, src, dst, size);
}

// cc: iop-gcc2.8.1 -Wall -O2 -G0
void sif_send_direct(unsigned int pos, int cmd, int *cp, int ps, void *dst, void *src, int size)
{
    cp[3] = cmd;
    sceSifSendCmd(pos, cp, ps, src, dst, size);
}

// cc: ee-gcc2.9-991111-01 -G0 -O2 -Wall -fsigned-char -fno-strict-aliasing
/* ZONE OF THE ENDERS (Oct.2000) */

unsigned int sif_send_mem(void *addr, void *data, unsigned int size)
{
    sceSifDmaData sd;

    sd.data = (u_int)data;
    sd.addr = (u_int)addr;
    sd.size = size;
    sd.mode = 0;

    return sceSifSetDma(&sd, 1);
}

// cc: iop-gcc2.8.1 -G0 -O2 -Wall -fsigned-char
/* ZONE OF THE ENDERS (Oct.2000) */

unsigned int sif_send_mem(void *addr, void *data, unsigned int size)
{
    sceSifDmaData sdd;
    int oldstat;
    int did;

    sdd.addr = (u_int)addr;
    sdd.data = (u_int)data;
    sdd.size = size;
    sdd.mode = 0;
    CpuSuspendIntr(&oldstat);
    did = sceSifSetDma(&sdd, 1);
    CpuResumeIntr(oldstat);
    return did;
}

// cc: iop-gcc2.8.1 -Wall -O2 -G0
typedef struct _JSIF_PACKET
{
    char unknown[8];
    int  used;        
    int  cmd;
    int data[19];
    unsigned int id;
} JSIF_PACKET;

extern JSIF_PACKET cmdpacket[8];

void sif_send_packet_and_data(unsigned int pos, int cmd, void *packet, int ps, void *src, void *dst, int size)
{
    int intr;
    JSIF_PACKET *found;
    JSIF_PACKET *pkt;
    int i;
    JSIF_PACKET *next;
    int *cdst;
    int *csrc;
    int words;
    unsigned int id;

    CpuSuspendIntr(&intr);

    found = NULL;
    while (!found)
    {
        pkt = cmdpacket;
        for (i = 0; i < 4; i++)
        {
            if (pkt->used != -1)
            {            
                if (pkt->id != 0 && sceSifDmaStat(pkt->id) < 0)
                {
                    pkt->id = 0;
                    pkt->used = -1;
                    found = pkt;
                }
            }
            else
            {
                found = pkt;
            }

            pkt++;
        }
    }

    found->used = 0;

    CpuResumeIntr(intr);

    next = found;
    next->cmd = cmd;

    if (ps < 0 || ps > 76)
    {
        printf("jsifman:packet SIZE OVER %d\n", ps);
    }

    if (ps > 0)
    {
        csrc = packet;
        cdst = next->data;

        for (words = ps >> 2; words > 0; words--)
        {
            *cdst++ = *csrc++;
        }
    }

    while ((id = sceSifSendCmd(pos, next, ps + 16, dst, src, size)) == 0);
    next->id = id;
}
