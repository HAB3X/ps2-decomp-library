/* misc: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.9-991111 -O2 -G0
void InsertAlarm(sceTimerAlarm *a)
{
    sceTimerAlarm *prev;
    sceTimerAlarm *cur;
    unsigned long t;

    t = (a->start + a->interval) - a->elapsed;
    prev = 0;
    cur = D_003FBE90.alarms;
    while (cur != 0) {
        if (t < (cur->start + cur->interval) - cur->elapsed) {
            break;
        }
        prev = cur;
        cur = prev->next;
    }
    a->prev = prev;
    a->next = cur;
    if (cur != 0) {
        cur->prev = a;
    }
    if (prev != 0) {
        prev->next = a;
    } else {
        D_003FBE90.alarms = a;
    }
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int UnlinkAlarm(int *a0)
{
    int *next;
    int *prev;

    next = (int *)a0[1];
    prev = (int *)a0[0];
    if (next != 0) {
        next[0] = (int)prev;
    } else {
        D_003FBEA8 = (int)prev;
    }
    if (prev != 0) {
        prev[1] = a0[1];
        a0[1] = 0;
    } else {
        a0[1] = 0;
    }
    return (int)prev;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
u_long iGetTimerSystemTime(void)
{
    return readSystemTime();
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
u_long GetTimerSystemTime(void)
{
    u_long now;
    int intr = DIntr();
    now = readSystemTime();
    if (intr) EIntr();
    return now;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int iAllocTimerCounter(void)
{
    Counter *c = g_Timer.freeList;
    if (c == 0) {
        return KE_NO_COUNTER;
    }
    g_Timer.usedCounters++;
    g_Timer.freeList = c->next;
    c->handler = 0;
    c->flags = 0;
    c->count = 0;
    g_Timer.uniqueKey++;
    c->key = ((g_Timer.uniqueKey << 1) & 0x3fe) | 1;
    return COUNTER_ID(c);
}

// cc: ee-gcc2.9-991111 -O2 -G0
void *AllocTimerCounter(void) {
    int a = DIntr();
    void *b = iAllocTimerCounter();
    if (a != 0) {
        EIntr();
    }
    return b;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int iFreeTimerCounter(int id)
{
    Counter *c = COUNTER_OF(id);
    if (id < 0 || (id & TIMER_ID_KEY_MASK) != c->key) return KE_ILLEGAL_ID;
    if (g_Timer.current == id) return KE_BUSY;
    if (c->flags & COUNTER_HANDLER) UnlinkAlarm(c);
    c->key = 0;
    c->flags = 0;
    c->next = g_Timer.freeList;
    g_Timer.freeList = c;
    g_Timer.usedCounters--;
    return KE_OK;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int iGetTimerUsedUnusedCounters(int *used, int *unused)
{
    if (g_Timer.intcHandler < 0) return KE_ERROR;
    if (used) *used = g_Timer.usedCounters;
    if (unused) *unused = TIMER_COUNTERS - g_Timer.usedCounters;
    return KE_OK;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int GetTimerUsedUnusedCounters(int *used, int *unused)
{
    int intr;
    int result;
    intr = DIntr();
    result = iGetTimerUsedUnusedCounters(used, unused);
    if (intr != 0) {
        EIntr();
    }
    return result;
}

// cc: ee-gcc2.9-991111 -O2 -G0
int iStartTimerCounter(int id)
{
    TimerCounter *t;
    long tm;
    int c;

    t = (TimerCounter *)(((u_int)id >> 10) << 6);
    if (id < 0 || (id & 0x3FF) != t->f08) {
        return 0x80008002;
    }
    if (D_003FBE90.f1C == id) {
        return 0x80000010;
    }
    if (t->f0C & 1) {
        return 1;
    }
    tm = iGetTimerSystemTime();
    t->f10 = tm;
    c = t->f0C | 1;
    t->f0C = c;
    if (c & 2) {
        InsertAlarm(t);
        SetNextComp(tm);
    }
    return 0;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int iStopTimerCounter(int id)
{
    Counter *c = COUNTER_OF(id);
    u_long now;
    if (id < 0 || (id & TIMER_ID_KEY_MASK) != c->key) return KE_ILLEGAL_ID;
    if (g_Timer.current == id) return KE_BUSY;
    if (!(c->flags & COUNTER_RUNNING)) return 0;
    now = iGetTimerSystemTime();
    c->count += now - c->base;
    c->flags &= ~COUNTER_RUNNING;
    if (c->flags & COUNTER_HANDLER) {
        UnlinkAlarm(c);
        SetNextComp(now);
    }
    return 1;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
u_long SetTimerCount(int id, u_long count)
{
    Counter *c = COUNTER_OF(id);
    int intr;
    u_long old;
    u_long now;
    intr = DIntr();
    if (id < 0 || (id & TIMER_ID_KEY_MASK) != c->key || g_Timer.current == id) {
        if (intr) EIntr();
        return -1;
    }
    old = c->count;
    if (c->flags & COUNTER_RUNNING) {
        now = iGetTimerSystemTime();
        old += now - c->base;
        c->base = now;
        c->count = count;
    } else {
        c->count = count;
    }
    if (intr) EIntr();
    return old;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
u_long isceTimerGetBaseTime(int id)
{
    Counter *c = COUNTER_OF(id);
    if (id < 0 || (id & TIMER_ID_KEY_MASK) != c->key) return -1;
    if (c->flags & COUNTER_RUNNING) return c->base - c->count;
    return 0;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
u_long iGetTimerCount(int id)
{
    Counter *c = COUNTER_OF(id);
    u_long count;
    if (id < 0 || (id & TIMER_ID_KEY_MASK) != c->key) return -1;
    count = c->count;
    if (c->flags & COUNTER_RUNNING) count += iGetTimerSystemTime() - c->base;
    return count;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int iSetTimerHandler(int id, u_long schedule, TimerHandler handler, void *arg)
{
    Counter *c = COUNTER_OF(id);
    if (id < 0 || (id & TIMER_ID_KEY_MASK) != c->key) return KE_ILLEGAL_ID;
    if (g_Timer.current == id) return KE_BUSY;
    if (c->flags & COUNTER_HANDLER) UnlinkAlarm(c);
    c->handler = handler;
    if (handler == 0) {
        c->flags &= ~COUNTER_HANDLER;
    } else {
        c->schedule = schedule;
        c->flags |= COUNTER_HANDLER;
        __asm__("sw $28,%0" : : "m"(c->gp) : "memory");
        c->arg = arg;
        if (c->flags & COUNTER_RUNNING) InsertAlarm(c);
    }
    SetNextComp(iGetTimerSystemTime());
    return KE_OK;
}

// cc: ee-gcc2.9-991111 -O2 -G0
void *SetTimerHandler(void *a, void *b, void *c, void *d)
{
    int state;
    void *r;

    state = DIntr();
    r = func_003B7400(a, b, c, d);
    if (state != 0) {
        EIntr();
    }
    return r;
}

// cc: ee-gcc2.9-991111 -O2 -G0
void TimerBusClock2USec(u_long clock, u_int *sec, u_int *usec)
{
    u_int s;

    s = clock / 147456000;
    if (sec != 0) {
        *sec = s;
    }
    if (usec != 0) {
        *usec = (clock - (u_long)s * 147456000) * 1000000 / 147456000;
    }
}

// cc: ee-gcc2.9-991111 -O2 -G0
unsigned long long TimerUSec2BusClock(unsigned int sec, unsigned int usec) {
    return (unsigned long long)sec * 147456000u
         + (unsigned long long)usec * 147456000u / 1000000u;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
float sceTimerBusClock2Freq(u_long clocks)
{
    return 147456000.0f / clocks;
}

// cc: ee-gcc2.96 -O2 -G0
u_long sceTimerFreq2BusClock(float freq)
{
    return 147456000.0f / freq;
}

// cc: ee-gcc2.9-991111 -O2 -G0
int _InitAlarm(void) {
    int i;
    D_00784040 = D_00783C40;
    for (i = 63; i >= 0; i--) {
        D_00783C40[i].next_00783C40 = &D_00783C40[i + 1];
    }
    D_00783C40[63].next_00783C40 = 0;
    return 0;
}

// cc: ee-gcc2.9-991111 -O2 -G0
int AlarmHandler(int id, int time, void *common, Alarm *a)
{
    int r;

    r = a->fn((((u_int)a << 4) | (id & 0xFE)) | 1, time, common, a->arg);
    if (r == 0) {
        a->next = D_00784040;
        D_00784040 = a;
        a->f4 = 0;
        return -1;
    }
    return r;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int ReleaseTimerAlarm(int id)
{
    Alarm *alarm;
    int intr;
    alarm = ALARM_OF(id);
    intr = DIntr();
    if (id < 0 || ((id ^ alarm->counter) & 0xff) != 0) {
        if (intr) EIntr();
        return KE_ILLEGAL_ID;
    }
    FreeTimerCounter(alarm->counter);
    alarm->next = freeAlarms;
    freeAlarms = alarm;
    alarm->counter = 0;
    if (intr) EIntr();
    return 0;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int iReleaseTimerAlarm(int id)
{
    Alarm *alarm;
    int result;
    alarm = ALARM_OF(id);
    if (id < 0 || ((id ^ alarm->counter) & 0xff) != 0) return KE_ILLEGAL_ID;
    result = iFreeTimerCounter(alarm->counter);
    if (result == 0) {
        alarm->next = freeAlarms;
        freeAlarms = alarm;
        alarm->counter = 0;
    }
    return result;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
NotifyEntry *sceSifSetRebootNotifyBuffer(NotifyEntry *table, int count)
{
    int intr;
    NotifyEntry *old;
    intr = DIntr();
    old = rebootNotifyTable;
    rebootNotifyTable = table;
    rebootNotifyCount = count;
    memset(table, 0, count << 4);
    if (intr) EIntr();
    return old;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int sceSifAddRebootNotifyHandler(unsigned int index, NotifyHandler func, void *data)
{
    NotifyEntry *table;
    unsigned int count;
    int intr;
    if ((int)index < 0) {
        index &= ~SCE_SIF_SYSTEM_NOTIFY;
        table = rebootNotifySysTable;
        count = SYSTEM_NOTIFY_SLOTS;
    } else {
        table = rebootNotifyTable;
        count = rebootNotifyCount;
    }
    if (index >= count) return KE_EINVAL;
    intr = DIntr();
    table[index].func = func;
    table[index].data = data;
    table[index].gp = GetGp();
    if (intr) EIntr();
    return 0;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int sceSifRemoveRebootNotifyHandler(unsigned int index)
{
    NotifyEntry *table;
    unsigned int count;
    if ((int)index < 0) {
        index &= ~SCE_SIF_SYSTEM_NOTIFY;
        table = rebootNotifySysTable;
        count = SYSTEM_NOTIFY_SLOTS;
    } else {
        table = rebootNotifyTable;
        count = rebootNotifyCount;
    }
    if (index >= count) return -SCE_EINVAL;
    table[index].func = 0;
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
double fabs(double x)
{
	__uint32_t high;
	GET_HIGH_WORD(high,x);
	SET_HIGH_WORD(x,high&0x7fffffff);
        return x;
}

// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
double floor(double x)
{
	__int32_t i0,i1,j0;
	__uint32_t i,j;
	EXTRACT_WORDS(i0,i1,x);
	j0 = ((i0>>20)&0x7ff)-0x3ff;
	if(j0<20) {
	    if(j0<0) {
		if(x+huge>0.0) {
		    if(i0>=0) {i0=i1=0;}
		    else if(((i0&0x7fffffff)|i1)!=0) { i0=0xbff00000;i1=0;}
		}
	    } else {
		i = (0x000fffff)>>j0;
		if(((i0&i)|i1)==0) return x;
		if(x+huge>0.0) {
		    if(i0<0) i0 += (0x00100000)>>j0;
		    i0 &= (~i); i1=0;
		}
	    }
	} else if (j0>51) {
	    if(j0==0x400) return x+x;
	    else return x;
	} else {
	    i = ((__uint32_t)(0xffffffff))>>(j0-20);
	    if((i1&i)==0) return x;
	    if(x+huge>0.0) {
		if(i0<0) {
		    if(j0==20) i0+=1;
		    else {
			j = i1 + (1<<(52-j0));
			if(j<(__uint32_t)i1) i0+=1;
			i1 = j;
		    }
		}
		i1 &= (~i);
	    }
	}
	INSERT_WORDS(x,i0,i1);
	return x;
}

// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
float atanf(float x)
{
    float w, s1, s2, z;
    int ix, hx, id;

    GET_FLOAT_WORD(hx, x);
    ix = hx & 0x7fffffff;
    if (ix >= 0x50800000) {
        if (hx > 0)
            return atanhi[3] + atanlo[3];
        else
            return -atanhi[3] - atanlo[3];
    }
    if (ix < 0x3ee00000) {
        if (ix < 0x31000000) {
            if (huge + x > one)
                return x;
        }
        id = -1;
    } else {
        x = fabsf(x);
        if (ix < 0x3f980000) {
            if (ix < 0x3f300000) {
                id = 0;
                x = ((float)2.0 * x - one) / ((float)2.0 + x);
            } else {
                id = 1;
                x = (x - one) / (x + one);
            }
        } else {
            if (ix < 0x401c0000) {
                id = 2;
                x = (x - (float)1.5) / (one + (float)1.5 * x);
            } else {
                id = 3;
                x = -(float)1.0 / x;
            }
        }
    }
    z = x * x;
    w = z * z;
    s1 = z * (aT[0] + w * (aT[2] + w * (aT[4] + w * (aT[6] + w * (aT[8] + w * aT[10])))));
    s2 = w * (aT[1] + w * (aT[3] + w * (aT[5] + w * (aT[7] + w * aT[9]))));
    if (id < 0)
        return x - x * (s1 + s2);
    else {
        z = atanhi[id] - ((x * (s1 + s2) - atanlo[id]) - x);
        return (hx < 0) ? -z : z;
    }
}

// cc: ee-gcc2.96 -O2 -G0
float cosf(float x)
{
    float y[2], z = 0.0f;
    int n, ix;

    GET_FLOAT_WORD(ix, x);

    /* |x| ~< pi/4 */
    ix &= 0x7fffffff;
    if (ix <= 0x3f490fd8) {
        return __kernel_cosf(x, z);
    } else {
        /* argument reduction needed */
        n = __ieee754_rem_pio2f(x, y);
        switch (n & 3) {
        case 0:
            return __kernel_cosf(y[0], y[1]);
        case 1:
            return -__kernel_sinf(y[0], y[1], 1);
        case 2:
            return -__kernel_cosf(y[0], y[1]);
        default:
            return __kernel_sinf(y[0], y[1], 1);
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0
float fabsf(float x)
{
    unsigned int ix;

    GET_FLOAT_WORD(ix, x);
    SET_FLOAT_WORD(x, ix & 0x7fffffff);
    return x;
}

// cc: ee-gcc2.96 -O2 -G0
float floorf(float x)
{
    int i0, j0;
    unsigned int i, ix;

    GET_FLOAT_WORD(i0, x);
    ix = (i0 & 0x7fffffff);
    j0 = (ix >> 23) - 0x7f;
    if (j0 < 23) {
        if (j0 < 0) {
            /* raise inexact if x != 0 */
            if (huge + x > (float)0.0) {
                /* return 0*sign(x) if |x|<1 */
                if (i0 >= 0) {
                    i0 = 0;
                } else if (!(ix < 0x00800000)) {
                    i0 = 0xbf800000;
                }
            }
        } else {
            i = (0x007fffff) >> j0;
            if ((i0 & i) == 0) {
                return x; /* x is integral */
            }
            if (huge + x > (float)0.0) {
                /* raise inexact flag */
                if (i0 < 0) {
                    i0 += (0x00800000) >> j0;
                }
                i0 &= (~i);
            }
        }
    } else {
        return x; /* x is integral */
    }
    SET_FLOAT_WORD(x, i0);
    return x;
}

// cc: ee-gcc2.96 -O2 -G0
float sinf(float x)
{
    float y[2], z = 0.0f;
    int n, ix;

    GET_FLOAT_WORD(ix, x);

    /* |x| ~< pi/4 */
    ix &= 0x7fffffff;
    if (ix <= 0x3f490fd8) {
        return __kernel_sinf(x, z, 0);
    } else {
        /* argument reduction needed */
        n = __ieee754_rem_pio2f(x, y);
        switch (n & 3) {
        case 0:
            return __kernel_sinf(y[0], y[1], 1);
        case 1:
            return __kernel_cosf(y[0], y[1]);
        case 2:
            return -__kernel_sinf(y[0], y[1], 1);
        default:
            return -__kernel_cosf(y[0], y[1]);
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0
void memcpy2(short *a0, unsigned short *a1, int a2) {
    unsigned short v;
    if (a2 <= 0) return;
    do {
        v = *a1;
        a1++;
        a2--;
        *a0 = v;
        a0++;
    } while (a2 > 0);
}

// cc: ee-gcc2.96 -O2 -G0
int OpenStreamHandle(int *a0) {
    adxf_SetCmdHstry(5, 0, a0, -1, -1);
    if (a0 == 0) {
        func_0033F130(&D_00451800);
        return -3;
    }
    {
        signed char v1 = *((signed char*)a0 + 1);
        if (v1 == 1) {
            return a0[5];
        }
        if (v1 == 3) {
            *((char*)a0 + 1) = 1;
            return a0[5];
        }
        if (a0[1] == 0) {
            func_0033F130(&D_00451828);
            return -1;
        }
        ADXSTM_Stop(a0[1]);
        Forward33B658_33E678();
        a0[8] = func_00328140(a0[1]) - a0[5];
        adxf_CloseSjStm(a0);
        *((char*)a0 + 1) = 1;
        Forward33B670_33E690();
        adxf_SetCmdHstry(5, 1, a0, -1, -1);
        return a0[5];
    }
}

// cc: ee-gcc2.96 -O2 -G0
int iosDeleteSema(int sema)
{
    LoaderSysDeleteExternalSemaList(sema);
    return DeleteSema(sema);
}

// cc: ee-gcc2.96 -O2 -G0
void StoreArgAndUpdateChildA(void *obj, int a1) {
    *(int *)((char *)obj + 8) = a1;
    func_0033C428(*(void **)((char *)obj + 4));
    func_0033C240(*(void **)((char *)obj + 4), a1);
}

// cc: ee-gcc2.96 -O2 -G0
void StoreArgAndUpdateChildB(void *obj, int a1) {
    *(int *)((char *)obj + 0x38) = a1;
    ADXB_SetAhxDecSmpl(*(void **)((char *)obj + 4), a1);
    ADXB_SetAc3DecSmpl(*(void **)((char *)obj + 4), a1);
}

// cc: ee-gcc2.96 -O2 -G0
void cvFsInit(void)
{
    extern char *volatile cvfs_build;
    int i;

    cvfs_build;
    if (cvfs_init_cnt == 0) {
        for (i = 0; i < CVFS_MAX_HANDLES; i++) {
            cvfs_handles[i].vtbl = 0;
            cvfs_handles[i].fd = 0;
        }
        for (i = CVFS_MAX_DEVICES - 1; i >= 0; i--) {
            cvfs_devices[i].name[0] = 0;
        }
        memset(cvfs_defdev, 0, sizeof(cvfs_defdev));
        cvfs_defdev[0] = 0;
    }
    cvfs_init_cnt++;
}

// cc: ee-gcc2.96 -O2 -G0
void cvFsFinish(void)
{
    int i;

    if (--cvfs_init_cnt != 0) {
        return;
    }
    for (i = 0; i < CVFS_MAX_HANDLES; i++) {
        if (cvfs_handles[i].vtbl != 0) {
            cvfs_handles[i].vtbl->close(cvfs_handles[i].fd);
        }
        cvfs_handles[i].vtbl = 0;
        cvfs_handles[i].fd = 0;
    }
    for (i = CVFS_MAX_DEVICES - 1; i >= 0; i--) {
        cvfs_devices[i].name[0] = 0;
    }
    memset(cvfs_defdev, 0, sizeof(cvfs_defdev));
    cvfs_defdev[0] = 0;
}

// cc: ee-gcc2.96 -O2 -G0
void *addDevice(char *name, void *(*openfn)(void))
{
    void *d;
    char *dst;
    int i;

    toUpperStr(name);
    d = openfn();
    i = 0;
    if (getDevice(name) != 0) return d;
    for (; i < 32; i++) {
        if (D_00755E80[i].name[0] == 0) break;
    }
    if (i == 32) return 0;
    D_00755E80[i].dev = d;
    dst = D_00755E80[i].name;
    func_003A5148(dst, name, strlen(name) + 1);
    return d;
}

// cc: ee-gcc2.96 -O2 -G0
char *getDevice(char *name)
{
    int len = strlen(name);
    unsigned int i;

    for (i = 0; i < 32; i++) {
        if (func_003A5BD8(name, D_00755E84 + i * 16, len) == 0) {
            return *(char **)(D_00755E84 - 4 + i * 16);
        }
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
void toUpperStr(unsigned char *str)
{
    unsigned int len = strlen((const char *)str);
    unsigned int i;

    for (i = 0; i < len + 1; i++) {
        int c = str[i];
        if (c >= 'a' && c <= 'z') {
            str[i] = c - 0x20;
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0
void cvFsDelDev(const char *devname)
{
    unsigned int len;
    unsigned int i;

    if (devname == 0) {
        cvFsError(cvFsDelDev_1_illegal_device_name);
        return;
    }
    len = strlen(devname);
    for (i = 0; i < CVFS_MAX_DEVICES; i++) {
        if (strncmp(devname, cvfs_devices[i].name, len) == 0) {
            cvfs_devices[i].name[0] = 0;
            return;
        }
    }
}

// cc: ee-gcc2.96 -O2 -G0
void cvFsSetDefDev(char *a0) {
    int len;
    if (a0 == 0) {
        Tramp_003302B0_003302E0(D_004531C8);
        return;
    }
    len = strlen(a0);
    if (len == 0) {
        D_00756080[0] = 0;
        return;
    }
    toUpperStr(a0);
    if (isExistDev(a0, len) == 1) {
        func_003A5148(D_00756080, a0, len + 1);
        return;
    }
    Tramp_003302B0_003302E0(D_004531F0);
}

// cc: ee-gcc2.96 -O2 -G0
int isExistDev(const char *name, int len)
{
    char *p = D_00755E84;
    int i;
    for (i = 0; i < 32; i++) {
        if (func_003A5BD8(name, p, len) == 0) return 1;
        p += 16;
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
char *variousProc(char *path, char *out, char *src)
{
    char *dev;

    if (*path == 0) {
        getDefDev(path);
        if (*path == 0) return 0;
    }
    addDevName(path, out);
    dev = getDevice(path);
    if (dev == 0) {
        getDefDev(path);
        dev = getDevice(path);
        if (dev == 0) return 0;
        func_003A57C4(out, src);
    }
    return dev;
}

// cc: ee-gcc2.96 -O2 -G0
int *cvFsOpen(char *fname, int mode, int arg)
{
    char path[304];
    char dev[304];
    int *hn;
    int *dv;
    int (*openfn)(char *, int, int);

    if (fname == 0) {
        Tramp_003302B0_003302E0(D_00453218);
        return 0;
    }
    getDevName(path, dev, fname);
    if (dev[0] == 0) {
        Tramp_003302B0_003302E0(D_00453218);
        return 0;
    }
    hn = allocCvFsHn();
    if (hn == 0) {
        Tramp_003302B0_003302E0(D_00453238);
        return 0;
    }
    dv = (int *)variousProc(path, dev, fname);
    hn[0] = (int)dv;
    if (dv == 0) {
        func_00330910(hn);
        Tramp_003302B0_003302E0(D_00453280);
        return 0;
    }
    openfn = (int (*)(char *, int, int))dv[4];
    if (openfn != 0) {
        hn[1] = openfn(dev, mode, arg);
    } else {
        func_00330910(hn);
        Tramp_003302B0_003302E0(D_004532A0);
        return 0;
    }
    if (hn[1] == 0) {
        func_00330910(hn);
        Tramp_003302B0_003302E0(D_004532B8);
        return 0;
    }
    return hn;
}

// cc: ee-gcc2.96 -O2 -G0
struct S003308A8 *allocCvFsHn(void)
{
    int i;

    for (i = 0; i < 0x28; i++) {
        if (D_00755D40[i].b == 0) {
            break;
        }
    }
    if (i == 0x28) {
        return 0;
    }
    return &D_00755D40[i];
}

// cc: ee-gcc2.96 -O2 -G0
void getDevName(char *devname, char *fname, const char *path)
{
    int i;
    int j;

    if (path == 0) {
        return;
    }
    for (i = 0; i < CVFS_PATH_SIZE - 7 && path[i] != ':' && path[i] != 0; i++) {
        devname[i] = path[i];
    }
    if (path[i] == 0) {
        devname[i] = 0;
        memcpy(fname, devname, strlen(devname) + 1);
        devname[0] = 0;
        return;
    }
    devname[i] = 0;
    i++;
    if (i == 2) {
        devname[0] = 0;
        i = 0;
    }
    for (j = i; j < CVFS_PATH_SIZE - 7 && path[j] != 0; j++) {
        fname[j - i] = path[j];
    }
    fname[j - i] = 0;
    toUpperStr(devname);
}

// cc: ee-gcc2.96 -O2 -G0
void getDefDev(char *dst)
{
    int len = strlen(D_00756080);

    if (D_00756080[0] == 0) {
        *dst = 0;
    } else {
        func_003A5148(dst, D_00756080, len + 1);
    }
}

// cc: ee-gcc2.96 -O2 -G0
int cvFsReqWr(CvFsHandle *hdl, int nsct, void *buf)
{
    int nreq = 0;

    if (hdl == 0) {
        cvFsError(cvFsReqWr_1_handle_error);
        return 0;
    }
    if (hdl->vtbl->req_wr != 0) {
        nreq = hdl->vtbl->req_wr(hdl->fd, nsct, buf);
    } else {
        cvFsError(cvFsReqWr_2_vtbl_error);
    }
    return nreq;
}

// cc: ee-gcc2.96 -O2 -G0
void cvFsStopTr(CvFsHandle *hdl)
{
    if (hdl == 0) {
        cvFsError(cvFsStopTr_1_handle_error);
        return;
    }
    if (hdl->vtbl->stop_tr != 0) {
        hdl->vtbl->stop_tr(hdl->fd);
        return;
    }
    cvFsError(cvFsStopTr_2_vtbl_error);
}

// cc: ee-gcc2.96 -O2 -G0
void cvFsExecServer(void) {
    int *p;
    int i;
    void (**q)(void);
    p = &D_00755E80;
    i = 0x1F;
    do {
        q = (void (**)(void))*p;
        p += 4;
        if (q != 0) {
            if (*q != 0) {
                (*q)();
            }
        }
        i--;
    } while (i >= 0);
}

// cc: ee-gcc2.96 -O2 -G0
int cvFsGetFileSizeByHndl(CvFsHandle *hdl)
{
    int size;

    if (hdl == 0) {
        cvFsError(cvFsGetFileSizeByHndl_1_illegal_file_handle);
        return -1;
    }
    size = 0x7FFFFFFF;
    if (hdl->vtbl->opt_fn1 != 0) {
        size = hdl->vtbl->opt_fn1(hdl->fd, CVFS_OPT_FILE_SIZE_BY_HNDL, 0, 0);
    }
    return size;
}

// cc: ee-gcc2.96 -O2 -G0
int cvFsGetSctLen(CvFsHandle *hdl)
{
    int len = 0;

    if (hdl == 0) {
        cvFsError(cvFsGetSctLen_1_handle_error);
        return 0;
    }
    if (hdl->vtbl->get_sct_len != 0) {
        len = hdl->vtbl->get_sct_len(hdl->fd);
    } else {
        cvFsError(cvFsGetSctLen_2_vtbl_error);
    }
    return len;
}

// cc: ee-gcc2.96 -O2 -G0
void cvFsSetSctLen(CvFsHandle *hdl, int len)
{
    if (hdl == 0) {
        cvFsError(cvFsSetSctLen_3_handle_error);
        return;
    }
    if (hdl->vtbl->set_sct_len != 0) {
        hdl->vtbl->set_sct_len(hdl->fd, len);
        return;
    }
    cvFsError(cvFsSetSctLen_4_vtbl_error);
}

// cc: ee-gcc2.96 -O2 -G0
int cvFsGetNumTr(CvFsHandle *hdl)
{
    int ntr = 0;

    if (hdl == 0) {
        cvFsError(cvFsGetNumTr_1_handle_error);
        return 0;
    }
    if (hdl->vtbl->get_num_tr != 0) {
        ntr = hdl->vtbl->get_num_tr(hdl->fd);
    } else {
        cvFsError(cvFsGetNumTr_2_vtbl_error);
    }
    return ntr;
}

// cc: ee-gcc2.96 -O2 -G0
int cvFsIsExistFile(const char *path)
{
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;

    getDevName(devname, fname, path);
    if (fname[0] == 0) {
        cvFsError(cvFsIsExistFile_1_illegal_file_name);
        return 0;
    }
    vtbl = variousProc(devname, fname, path);
    if (vtbl == 0) {
        /* Retail reports the miss and still reads the table. */
        cvFsError(cvFsIsExistFile_3_device_not_found);
    }
    if (vtbl->is_exist_file != 0) {
        return vtbl->is_exist_file(fname);
    }
    cvFsError(cvFsIsExistFile_4_vtbl_error);
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int cvFsLoadDirInfo(const char *path, void *work, int nfile)
{
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;
    int nload;

    getDevName(devname, fname, path);
    nload = 0;
    if (devname[0] == 0) {
        getDefDev(devname);
        if (devname[0] == 0) {
            cvFsError(cvFsIsExistFile_2_illegal_device_name);
            return 0;
        }
    }
    addDevName(devname, fname);
    vtbl = getDevice(devname);
    if (vtbl != 0 && vtbl->load_dir_info != 0) {
        nload = vtbl->load_dir_info(path, work, nfile);
    }
    return nload;
}

// cc: ee-gcc2.96 -O2 -G0
int cvFsGetMaxByteRate(CvFsHandle *hdl)
{
    if (hdl == 0) {
        cvFsError(cvFsGetMaxByteRate_1_handle_error);
    } else if (hdl->vtbl->get_max_byte_rate != 0) {
        return hdl->vtbl->get_max_byte_rate(hdl->fd);
    } else {
        cvFsError(cvFsGetMaxByteRate_2_vtbl_error);
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
char *cvFsGetDevName(CvFsHandle *hdl)
{
    int i;

    if (hdl == 0) {
        cvFsError(cvFsGetDevName_1_vtbl_error);
        return 0;
    }
    for (i = 0; i < CVFS_MAX_DEVICES; i++) {
        if (cvfs_devices[i].vtbl == hdl->vtbl) {
            break;
        }
    }
    /* Retail does not check for a miss: it returns the name past the table. */
    return cvfs_devices[i].name;
}

// cc: ee-gcc2.96 -O2 -G0
int cvFsOptFn1(CvFsHandle *hdl, int code, int arg)
{
    int result = 0;

    if (hdl == 0) {
        cvFsError(cvFsOptFn1_1_handle_error);
        return 0;
    }
    if (hdl->vtbl->opt_fn1 != 0) {
        result = hdl->vtbl->opt_fn1(hdl->fd, code, arg);
    } else {
        cvFsError(cvFsOptFn1_2_vtbl_error);
    }
    return result;
}

// cc: ee-gcc2.96 -O2 -G0
int cvFsOptFn2(CvFsHandle *hdl, int code, int arg)
{
    int result = 0;

    if (hdl == 0) {
        cvFsError(cvFsOptFn2_1_handle_error);
        return 0;
    }
    if (hdl->vtbl->opt_fn2 != 0) {
        result = hdl->vtbl->opt_fn2(hdl->fd, code, arg);
    } else {
        cvFsError(cvFsOptFn2_2_vtbl_error);
    }
    return result;
}

// cc: ee-gcc2.96 -O2 -G0
int isNeedDevName(char *name)
{
    char *dev;
    int (*fn)(int, int, int, int);

    dev = getDevice(name);
    if (dev == 0) return 0;
    fn = *(int (**)(int, int, int, int))(dev + 0x60);
    if (fn != 0) {
        return fn(0, 100, 0, 0);
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
void addDevName(char *dev, char *path)
{
    if (dev == 0) {
        dev = Obj0000_Get_D_00756080_3306C8();
    }
    if (isNeedDevName(dev) == 1) {
        func_003A57C4(D_00756090, path);
        func_003A6C58(path, D_00453D80, dev, D_00756090);
    }
}

// cc: ee-gcc2.96 -O2 -G0
long long cvFsGetNumTr64(CvFsHandle *hdl)
{
    long long ntr = 0;

    if (hdl == 0) {
        cvFsError(cvFsGetNumTr64_1_handle_error);
        return 0;
    }
    if (hdl->vtbl->opt_fn1 != 0) {
        ntr = ((long long)hdl->vtbl->opt_fn1(hdl->fd, CVFS_OPT_NUM_TR64_HIGH, 0, 0) << 32)
            + (unsigned int)hdl->vtbl->opt_fn1(hdl->fd, CVFS_OPT_NUM_TR64_LOW, 0, 0);
    }
    return ntr;
}

// cc: ee-gcc2.96 -O2 -G0
long long cvFsGetFileSize64(const char *path)
{
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;
    long long size = 0;
    int high;

    getDevName(devname, fname, path);
    vtbl = variousProc(devname, fname, path);
    if (vtbl->opt_fn1 != 0) {
        high = vtbl->opt_fn1(path, CVFS_OPT_FILE_SIZE64_HIGH, fname, 0);
        size = ((long long)high << 32)
             + (unsigned int)vtbl->opt_fn1(path, CVFS_OPT_FILE_SIZE64_LOW, fname, 0);
    }
    return size;
}

// cc: ee-gcc2.96 -O2 -G0
long long cvFsGetFileSizeEx64(const char *path, int arg)
{
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;
    long long size;
    int high;

    /* Retail looks the device up before the path is split into devname. */
    vtbl = getDevice(devname);
    if (vtbl == 0) {
        return 0;
    }
    getDevName(devname, fname, path);
    size = 0;
    if (vtbl->opt_fn1 != 0) {
        high = vtbl->opt_fn1(path, CVFS_OPT_FILE_SIZE_EX64_HIGH, fname, arg);
        size = ((long long)high << 32)
             + (unsigned int)vtbl->opt_fn1(path, CVFS_OPT_FILE_SIZE_EX64_LOW, fname, arg);
    }
    return size;
}

// cc: ee-gcc2.96 -O2 -G0
int cvFsGetFsys64Info(CvFsHandle *hdl)
{
    int result = 0;

    if (hdl == 0) {
        cvFsError(cvFsGetFsys64Info_1_handle_error);
        return 0;
    }
    if (hdl->vtbl->opt_fn1 != 0) {
        result = hdl->vtbl->opt_fn1(hdl->fd, CVFS_OPT_FSYS64_INFO, 0, 0);
    }
    return result;
}

// cc: ee-gcc2.96 -O2 -G0
int dvCiCdSearchFile(int a0, int a1) {
    int r;
    PushGlobalD8478History_331C78(0x8000);
    r = sceCdLayerSearchFile(a0, a1, D_003D90DC);
    PushGlobalD8478History_331C78(0x8001);
    return r;
}

// cc: ee-gcc2.96 -O2 -G0
void dvCiExecHndl(void *a0){ char *s0=(char*)a0;
 if(*(int*)(s0+0x1C)==0) return;
 Forward33B568_33B688();
 switch(func_003312B0(*(void**)(s0+0x1C))){
 case 9: *(char*)(s0+0x2)=3;
  func_00331070(*(void**)(s0+0x1C)); *(int*)(s0+0x1C)=0; break;
 case 8: break;
 case 7: break;
 case 6: break;
 case 5: break;
 case 4: break;
 case 3: *(int*)(s0+0x14)=*(int*)(s0+0x10); *(int*)(s0+0xC)+=*(int*)(s0+0x10); *(char*)(s0+0x2)=1;
  func_00331070(*(void**)(s0+0x1C)); *(int*)(s0+0x1C)=0; break;
 case 2: break;
 case 1: break;
 case 0: *(char*)(s0+0x2)=0;
  func_00331070(*(void**)(s0+0x1C)); *(int*)(s0+0x1C)=0; break; }
 Forward33B5C8_33B6B8(); }

// cc: ee-gcc2.96 -O2 -G0
void dvCiExecServer(void) {
    int s2;
    char *s0;
    int s1;
    if (SVM_TestAndSet(&D_003D90E0) != 0) {
        s2 = 1;
        s0 = D_003D9150;
        s1 = 0x27;
        do {
            if (*s0 == s2) {
                dvCiExecHndl(s0);
            }
            s1--;
            s0 += 0x48;
        } while (s1 >= 0);
        D_003D90E0 = 0;
    }
}

// cc: ee-gcc2.96 -O2 -G0
int dvCiIsExistFile(char *file)
{
    CriFileStat st;

    if (file == 0)
        return 0;
    dvci_get_fstate(file, &st);
    if (st.found == 0) {
        func_00333390(file, D_003D9C90);
        PushGlobalD8478History_331C78(0x8100);
        func_00398DA0(0);
        PushGlobalD8478History_331C78(0x8101);
        if (dvCiCdSearchFile(&st, D_003D9C90) == 0)
            return 0;
    }
    return 1;
}

// cc: ee-gcc2.96 -O2 -G0
void dvCiClose(unsigned char *a0) {
    if (a0 == 0) {
        return;
    }
    if (a0[2] >= 2) {
        dvCiStopTr();
    }
    a0[0] = 0;
    Forward3A52F0_332BE0(a0);
}

// cc: ee-gcc2.96 -O2 -G0
int dvCiSeek(struct DVCI *hn, int off, int whence)
{
    int pos, len;
    if (hn == 0) {
        func_00332808(hn, D_00454458);
        return 0;
    }
    if (whence == 0) hn->fC = off;
    else if (whence == 2) hn->fC = hn->f8 + off;
    else if (whence == 1) hn->fC = hn->fC + off;
    len = hn->f8;
    pos = hn->fC;
    hn->f14 = 0;
    if (pos >= len) pos = len;
    if (pos < 0) pos = 0;
    hn->fC = pos;
    return pos;
}

// cc: ee-gcc2.96 -O2 -G0
void dvCiSetRootDir(char *dirname)
{
    char c;

    if (dirname == 0) {
        D_003D9DE0[0] = 0;
        return;
    }
    if (dirname[0] != 0x2F && dirname[0] != 0x5C) {
        *(Str2 *)D_003D9DE0 = *(Str2 *)D_004544E0;
    } else {
        D_003D9DE0[0] = 0;
    }
    func_003A53A8(D_003D9DE0, dirname);
    c = dirname[strlen(dirname) - 1];
    if (c == 0x2F || c == 0x5C) {
        D_003D9DE0[strlen(D_003D9DE0) - 1] = 0;
    }
}

// cc: ee-gcc2.96 -O2 -G0
int htCiGetInterface(void) {
    D_003D9F68;
    htCiSetRootDir(0);
    setDevName(0);
    return (int)&D_003D9F78;
}

// cc: ee-gcc2.96 -O2 -G0
void htCiExecHndl(void *a0){ char *s0=(char*)a0;
 if(*(int*)(s0+0x2C)==0) return;
 Forward33B568_33B688();
 switch(func_003312B0(*(void**)(s0+0x2C))){
 case 9: *(char*)(s0+0x2)=3;
  func_00331070(*(void**)(s0+0x2C)); *(int*)(s0+0x2C)=0; break;
 case 8: break;
 case 7: break;
 case 6: break;
 case 5: break;
 case 4: break;
 case 3: *(int*)(s0+0x28)=*(int*)(s0+0x24); *(int*)(s0+0x1C)+=*(int*)(s0+0x24); *(char*)(s0+0x2)=1;
  func_00331070(*(void**)(s0+0x2C)); *(int*)(s0+0x2C)=0; break;
 case 2: break;
 case 1: break;
 case 0: *(char*)(s0+0x2)=0;
  func_00331070(*(void**)(s0+0x2C)); *(int*)(s0+0x2C)=0; break; }
 Forward33B5C8_33B6B8(); }

// cc: ee-gcc2.96 -O2 -G0
void htCiExecServer(void) {
    int s2;
    char *s0;
    int s1;
    if (SVM_TestAndSet(&D_003D9F74) != 0) {
        s2 = 1;
        s0 = D_003D9FE0;
        s1 = 0xC;
        do {
            if (*s0 == s2) {
                htCiExecHndl(s0);
            }
            s1--;
            s0 += 0x30;
        } while (s1 >= 0);
        D_003D9F74 = 0;
    }
}

// cc: ee-gcc2.96 -O2 -G0
int htCiIsExistFile(int a0) {
    int local[4];
    int r;

    if (a0 == 0) return 0;
    htci_get_finf(a0, local);
    if (local[1] == 0) {
        func_00334D68(a0, &D_003DA250);
        PushGlobalD8478History_331C78(0x4200);
        r = SRD_SceOpen(&D_003DA250, 1);
        PushGlobalD8478History_331C78(0x4201);
        if (r < 0) return 0;
        PushGlobalD8478History_331C78(0x4300);
        SRD_SceClose(r);
        PushGlobalD8478History_331C78(0x4301);
    }
        return 1;
}

// cc: ee-gcc2.96 -O2 -G0
int htCiSeek(int *hn, int off, int mode)
{
    int pos;

    if (hn == 0) {
        func_00334008(hn, D_00454960);
        return 0;
    }
    if (mode == 0) {
        hn[7] = off;
    } else if (mode == 2) {
        hn[7] = hn[4] + off;
    } else if (mode == 1) {
        hn[7] = hn[7] + off;
    }
    hn[10] = 0;
    pos = hn[7];
    if (pos >= hn[4]) pos = hn[4];
    if (pos < 0) pos = 0;
    hn[7] = pos;
    return pos;
}

// cc: ee-gcc2.96 -O2 -G0
int htCiReqRd(struct HTCI_RD *hn, int nsct, void *buf)
{
    long long lim;
    int n;
    int d;
    int mode;

    if (hn == 0) { func_00334008(hn, D_00454960); return 0; }
    if (nsct < 0) { func_00334008(hn, D_00454978); return 0; }
    if (buf == 0) { func_00334008(hn, D_00454998); return 0; }
    if (htci_is_exec_hn(hn) == 1) return 0;
    if (hn->stat == 2) return 0;
    if (nsct == 0) {
        hn->stat = 1;
        return 0;
    }
    hn->f2C = SRD_Create();
    if (hn->f2C == 0) return 0;
    hn->f20 = (int)buf;
    d = hn->f10 - hn->f1C;
    n = (nsct < d) ? nsct : d;
    hn->f24 = n;
    lim = (long long)(nsct << 11);
    if ((unsigned long long)hn->fsize < (unsigned long long)lim) lim = hn->fsize;
    htci_zero_padding(hn);
    if (SRD_ReqRdHst(hn->f2C, hn->f18, hn->f1C, lim, buf) == 0) return 0;
    mode = D_003DA390;
    if (mode == 1) {
        func_00331BF0();
        CdSrd_finishRead();
        hn->f1C = hn->f1C + hn->f24;
        func_00331070(hn->f2C);
        hn->f2C = 0;
        hn->stat = mode;
        hn->f28 = hn->f24;
    } else {
        hn->stat = 2;
        hn->f28 = 0;
    }
    hn->f14 = 0;
    return hn->f24;
}

// cc: ee-gcc2.96 -O2 -G0
void htCiSetOpenMode(int a0) {
    if (a0 == 0) {
        D_003DA390 = 0x8001;
    } else if (a0 == 1) {
        D_003DA390 = a0;
    } else {
        D_003DA390 = 0x8001;
    }
}

// cc: ee-gcc2.96 -O2 -G0
void htCiSetRootDir(const char *path)
{
    if (path == 0) {
        D_003DA398[0] = 0;
        return;
    }
    if (path[0] != '/' && path[0] != '\\') {
        memcpy(D_003DA398, D_00454A00, 2);
    } else {
        D_003DA398[0] = 0;
    }
    func_003A57C4(D_003DA398, path);
}

// cc: ee-gcc2.96 -O2 -G0
void setDevName(const char *dev)
{
    if (dev == 0) {
        memcpy(D_003DA4A0, D_00454BB0, 6);
        return;
    }
    func_003A57C4(D_003DA4A0, dev);
}

// cc: ee-gcc2.96 -O2 -G0
void ResetBufferOnFirstEnterA(void) {
    if (D_003E3AC8 == 0) {
        func_003A52F0(D_003E3AD0, 0, 0x480);
    }
    D_003E3AC8 = D_003E3AC8 + 1;
}

// cc: ee-gcc2.96 -O2 -G0
void ResetBufferOnFirstEnterC(void) {
    if (D_003E7FE8 == 0) {
        func_003A52F0(D_003E7FF0, 0, 0xC00);
    }
    D_003E7FE8 = D_003E7FE8 + 1;
}

// cc: ee-gcc2.96 -O2 -G0
void PrintfErrorReport(void *a0, ...) {
    func_003A52F0(D_003E9990, 0, 0x80);
    func_003A7AE8(D_003E9990, a0, (char *)__builtin_next_arg(a0) - 0x38);
    if (D_007588B0.fn != 0)
        D_007588B0.fn(D_007588B0.arg, D_003E9990);
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
// formerly: _motionCompensation
int _motionComp0(_sceMpegDecoder *dec, int MBA, int MBAinc, int macroblock_type, int motion_type,
                        int PMV[2][2][2], int mv_field_sel[2][2], int dmvector[2])
{
    int intra = macroblock_type & MB_INTRA;
    int bx = MBA % dec->mb_width;
    int by = MBA / dec->mb_width;
    int x = bx * 16;
    int y = by * 16;
    _sceMpegPicture *picture;

    if (intra) {
        while ((D9_CHCR >> 8) & 1)
            ;
        dec->spr[dec->mb_buffer].predicted = 0;
    } else {
        if ((unsigned int)(motion_type - 1) >= 3) {
            _sceMpegError1(dec, "Invalid modion type -- ignored(%d)", motion_type);
            dec->error = 1;
            return 0;
        }
        _getAllRefs(dec, x, y, macroblock_type, motion_type, PMV, mv_field_sel, dmvector);
        while ((D9_CHCR >> 8) & 1)
            ;
        _dmaRefImage(dec);
        dec->spr[dec->mb_buffer].predicted = 1;
    }
    if (MBAinc == 1 && (macroblock_type & MB_PATTERN)) {
        dec->spr[dec->mb_buffer].skipped = MBAinc;
    } else {
        dec->spr[dec->mb_buffer].skipped = 0;
    }
    dec->spr[dec->mb_buffer].intra = intra;
    if (dec->picture_structure == MPEG_FRAME_PICTURE) {
        dec->spr[dec->mb_buffer].dest =
            dec->slots[0].decode->base + (bx * dec->slots[0].decode->mb_height + by) * 384;
    } else {
        picture = dec->picture_structure == MPEG_BOTTOM_FIELD ? dec->slots[2].decode : dec->slots[1].decode;
        dec->spr[dec->mb_buffer].dest = picture->base + (bx * picture->mb_height + by) * 384;
    }
    return 1;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void _getAllRefs(_sceMpegDecoder *dec, int x, int y, int macroblock_type, int motion_type, int PMV[2][2][2],
                      int mv_field_sel[2][2], int dmvector[2])
{
    int bottom;
    int dstParity = 1;
    int average = 0;
    int DMV[2][2];
    _sceMpegPicture *refs[2][2];

    dec->spr[dec->mb_buffer].pred_count = 0;
    if ((macroblock_type & MB_MOTION_FORWARD) || dec->picture_coding_type == P_TYPE) {
        if (dec->picture_structure == MPEG_FRAME_PICTURE) {
            if (motion_type == MC_FRAME || !(macroblock_type & MB_MOTION_FORWARD)) {
                _getRef0(dec, dec->slots[0].ref_image, 0, 0, 0, 16, x, y, PMV[0][0][0], PMV[0][0][1], 0, 0);
            } else if (motion_type == MC_FIELD) {
                _getRef0(dec, dec->slots[0].ref_image, mv_field_sel[0][0], 0, 0, 8, x, y, PMV[0][0][0],
             PMV[0][0][1] >> 1, MC_FIELD, 0);
                _getRef0(dec, dec->slots[0].ref_image, mv_field_sel[1][0], 1, 0, 8, x, y, PMV[1][0][0],
             PMV[1][0][1] >> 1, MC_FIELD, 0);
            } else if (motion_type == MC_DMV) {
                _dualPrimeVector(dec, DMV, dmvector, PMV[0][0][0], PMV[0][0][1] >> 1);
                _getRef0(dec, dec->slots[0].ref_image, 0, 0, 0, 8, x, y, PMV[0][0][0], PMV[0][0][1] >> 1, 1, 0);
                _getRef0(dec, dec->slots[0].ref_image, 1, 0, 0, 8, x, y, DMV[0][0], DMV[0][1], 1, 1);
                _getRef0(dec, dec->slots[0].ref_image, 1, 1, 0, 8, x, y, PMV[0][0][0], PMV[0][0][1] >> 1, 1, 0);
                _getRef0(dec, dec->slots[0].ref_image, 0, 1, 0, 8, x, y, DMV[1][0], DMV[1][1], 1, 1);
            } else {
                _sceMpegError1(dec, "(a) invalid motion_type(%d)-0", motion_type);
            }
        } else {
            refs[0][0] = dec->slots[1].ref_image;
            refs[0][1] = dec->slots[2].ref_image;
            refs[1][0] = dec->slots[1].prev_image;
            refs[1][1] = dec->slots[2].prev_image;
            bottom = dec->picture_structure == MPEG_BOTTOM_FIELD;
            if (dec->picture_coding_type == P_TYPE && dec->second_field && bottom != mv_field_sel[0][0]) {
                dstParity = 1;
            } else {
                dstParity = 0;
            }
            if (motion_type == MC_FIELD || !(macroblock_type & MB_MOTION_FORWARD)) {
                _getRef0(dec, refs[dstParity][mv_field_sel[0][0]], 0, 0, 0, 16, x, y, PMV[0][0][0], PMV[0][0][1], 0,
             0);
            } else if (motion_type == MC_16X8) {
                _getRef0(dec, refs[dstParity][mv_field_sel[0][0]], 0, 0, 0, 8, x, y, PMV[0][0][0], PMV[0][0][1], 0,
             0);
                if (dec->picture_coding_type == P_TYPE && dec->second_field && bottom != mv_field_sel[1][0]) {
                    dstParity = 1;
                } else {
                    dstParity = 0;
                }
                _getRef0(dec, refs[dstParity][mv_field_sel[1][0]], 0, 0, 8, 8, x, y, PMV[1][0][0], PMV[1][0][1], 0,
             0);
            } else if (motion_type == MC_DMV) {
                if (dec->second_field) {
                    dstParity = 1;
                } else {
                    dstParity = 0;
                }
                _dualPrimeVector(dec, DMV, dmvector, PMV[0][0][0], PMV[0][0][1]);
                _getRef0(dec, refs[0][bottom], 0, 0, 0, 16, x, y, PMV[0][0][0], PMV[0][0][1], 0, 0);
                _getRef0(dec, refs[dstParity][!bottom], 0, 0, 0, 16, x, y, DMV[0][0], DMV[0][1], 0, 1);
            } else {
                _sceMpegError1(dec, "(b) invalid motion_type(%d)-1", motion_type);
            }
        }
        average = 1;
    }
    if (macroblock_type & MB_MOTION_BACKWARD) {
        if (dec->picture_structure == MPEG_FRAME_PICTURE) {
            dstParity = 1;
            if (motion_type == MC_FRAME) {
                _getRef0(dec, dec->slots[0].prev_image, 0, 0, 0, 16, x, y, PMV[0][1][0], PMV[0][1][1], 0, average);
            } else {
                _getRef0(dec, dec->slots[0].prev_image, mv_field_sel[0][1], 0, 0, 8, x, y, PMV[0][1][0],
             PMV[0][1][1] >> 1, dstParity, average);
                _getRef0(dec, dec->slots[0].prev_image, mv_field_sel[1][1], 1, 0, 8, x, y, PMV[1][1][0],
             PMV[1][1][1] >> 1, dstParity, average);
            }
        } else if (motion_type == MC_FIELD) {
            _getRef0(dec, mv_field_sel[0][1] ? dec->slots[2].prev_image : dec->slots[1].prev_image, 0, 0, 0, 16, x, y,
                     PMV[0][1][0], PMV[0][1][1], 0, average);
        } else if (motion_type == MC_16X8) {
            _getRef0(dec, mv_field_sel[0][1] ? dec->slots[2].prev_image : dec->slots[1].prev_image, 0, 0, 0, 8, x, y,
                     PMV[0][1][0], PMV[0][1][1], 0, average);
            _getRef0(dec, mv_field_sel[1][1] ? dec->slots[2].prev_image : dec->slots[1].prev_image, 0, 0, 8, 8, x, y,
                     PMV[1][1][0], PMV[1][1][1], 0, average);
        } else {
            _sceMpegError1(dec, "(c) invalid motion_type(%d)-2", motion_type);
        }
    }
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void _getRef0(_sceMpegDecoder *dec, _sceMpegPicture *ref, int refParity, int dstParity, int dstRow, int rows,
              int x, int y, int mvx, int mvy, int fieldMode, int average)
{
    unsigned int work;
    int n;
    _sceMpegMcFetch *luma;
    _sceMpegMcFetch *chroma;
    int lx;
    int ly;
    int lbx;
    int lby;
    int ry;
    int hx;
    int hy;
    int mode;
    int block;
    unsigned char *buffer;
    unsigned char *cbuffer;
    int cmvx;
    int cmvy;
    int cbx;
    int cby;
    int crow;
    int crows;

    work = dec->mc_work;
    n = dec->spr[dec->mb_buffer].pred_count;
    luma = &dec->spr[dec->mb_buffer].luma[n];
    chroma = &dec->spr[dec->mb_buffer].chroma[n];
    lx = (mvx >> 1) + x;
    if (fieldMode) {
        ly = ((mvy >> 1) << 1) + (dstRow + refParity) + y;
    } else {
        ly = (mvy >> 1) + (dstRow + refParity) + y;
    }
    hy = mvy & 1;
    hx = mvx & 1;
    lbx = lx >> 4;
    lby = ly >> 4;
    block = lbx * ref->mb_height + lby;
    luma->column = lx - (lbx << 4);
    luma->dst = (short *)(work + ((dstParity + dstRow) << 5));
    ry = ly - (lby << 4);
    if (hy) {
        if (ry + (rows << fieldMode) >= 16) {
            luma->rows = (16 >> fieldMode) - (ry >> fieldMode) - 1;
            luma->rows_below = rows - luma->rows;
        } else {
            luma->rows = rows;
            luma->rows_below = 0;
        }
    } else {
        if (ry + (rows << fieldMode) >= 17) {
            luma->rows = (16 >> fieldMode) - (ry >> fieldMode);
            luma->rows_below = rows - luma->rows;
        } else {
            luma->rows = rows;
            luma->rows_below = 0;
        }
    }
    buffer = (unsigned char *)dec->spr[dec->mb_buffer].src + n * 1536;
    luma->left = buffer + ry * 16;
    luma->right = buffer + (ry * 16 + 768);
    luma->pitch = 16 << fieldMode;
    mode = (average << 2) | (hx << 1) | hy;
    /* The chroma fetch reuses the luma coordinates, half-sample flags and (for the row) ly. */
    /* matching construct: gen.py statement-order search — order of the chroma setup statements */
    cmvy = mvy / 2;
    crows = rows >> 1;
    cmvx = mvx / 2;
    lx = (cmvx >> 1) + (x >> 1);
    crow = dstRow >> 1;
    if (fieldMode) {
        ly = ((cmvy >> 1) << 1) + (crow + refParity) + (y >> 1);
    } else {
        ly = (cmvy >> 1) + (crow + refParity) + (y >> 1);
    }
    cby = ly >> 3;
    ly -= cby << 3;
    cbx = lx >> 3;
    hx = cmvx & 1;
    hy = cmvy & 1;
    chroma->column = lx - (cbx << 3);
    chroma->dst = (short *)(work + 512 + ((dstParity + crow) << 4));
    if (hy) {
        if (ly + (crows << fieldMode) >= 8) {
            chroma->rows = (8 >> fieldMode) - (ly >> fieldMode) - 1;
            chroma->rows_below = crows - chroma->rows;
        } else {
            chroma->rows = crows;
            chroma->rows_below = 0;
        }
    } else {
        if (ly + (crows << fieldMode) >= 9) {
            chroma->rows = (8 >> fieldMode) - (ly >> fieldMode);
            chroma->rows_below = crows - chroma->rows;
        } else {
            chroma->rows = crows;
            chroma->rows_below = 0;
        }
    }
    cbuffer = buffer + ((cbx - lbx) * 2 + (cby - lby)) * 384;
    chroma->left = cbuffer + (ly * 8 + 256);
    chroma->right = cbuffer + (ly * 8 + 1024);
    chroma->pitch = 8 << fieldMode;
    dec->spr[dec->mb_buffer].block[n] = (unsigned char *)ref->base + block * 384;
    dec->spr[dec->mb_buffer].block_right[n] = (unsigned char *)ref->base + (block + ref->mb_height) * 384;
    dec->spr[dec->mb_buffer].luma_kernel[n] = _rix[mode];
    dec->spr[dec->mb_buffer].chroma_kernel[n] = _ri0[(average << 2) | (hx << 1) | hy];
    dec->spr[dec->mb_buffer].pred_count++;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void _doMC(_sceMpegDecoder *dec, int buffer)
{
    int n;

    if (dec->spr[buffer].predicted) {
        for (n = 0; n < dec->spr[buffer].pred_count; n++) {
            dec->spr[buffer].luma_kernel[n](&dec->spr[buffer].luma[n]);
            dec->spr[buffer].chroma_kernel[n](&dec->spr[buffer].chroma[n]);
        }
    }
    if (dec->spr[buffer].intra && dec->spr[buffer].empty) {
        _sceMpegError(dec, "intra && skip MB");
    }
    if (dec->spr[buffer].intra) {
        _copyRefImage((unsigned char *)dec->spr[buffer].dest, (short *)dec->spr[buffer].dst);
    } else if (dec->spr[buffer].empty) {
        _copyRefImage((unsigned char *)dec->spr[buffer].dest, (short *)dec->mc_work);
    } else {
        _copyAddRefImage((unsigned char *)dec->spr[buffer].dest, (short *)dec->mc_work,
                         (short *)dec->spr[buffer].dst);
    }
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
void _copyAddRefImage(void *dst, void *ref, void *diff)
{
    __asm__ __volatile__(".set noreorder\n"
                         "addiu $12, $0, 0x18\n"
                         "lui $10, %%hi(_maxval)\n"
                         "addiu $10, $10, %%lo(_maxval)\n"
                         "lq $11, 0x0($10)\n"
                         "1:\n"
                         "lq $8, 0x0($5)\n"
                         "addi $12, $12, -0x1\n"
                         "lq $13, 0x0($6)\n"
                         "addiu $4, $4, 0x10\n"
                         "lq $9, 0x10($5)\n"
                         "paddh $8, $8, $13\n"
                         "lq $2, 0x10($6)\n"
                         "pminh $8, $8, $11\n"
                         "paddh $9, $9, $2\n"
                         "pmaxh $8, $8, $0\n"
                         "pminh $9, $9, $11\n"
                         "addiu $5, $5, 0x20\n"
                         "pmaxh $9, $9, $0\n"
                         "addiu $6, $6, 0x20\n"
                         "ppacb $10, $9, $8\n"
                         "bnez $12, 1b\n"
                         "sq $10, -0x10($4)\n"
                         ".set reorder\n" ::
                             : "$2", "$8", "$9", "$10", "$11", "$12", "$13", "memory");
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
void _ipuSetMPEG1(int on)
{
    int *reg = (int *)IPU_CTRL;
    *reg = (*reg & 0xFF7FFFFF) | (on << 23);
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
// formerly: _waitBdec
int _waitBdecOut(_sceMpegDecoder *dec)
{
    int ok = 1;
    sceMpegCbData cbdata;
    sceMpegCbData cbdma;
    long long top;
    unsigned int bp;

    _waitIpuIdle(dec);
    while (D3_QWC != 0 && !(IPU_CTRL & IPU_CTRL_ECD)) {
        if (D4_QWC == 0 && !(D4_CHCR & D_CHCR_STR)) {
            cbdata.type = sceMpegCbNodata;
            _sceMpegDispatchMpegCallback(dec->mp, &cbdata);
        }
        if (dec->abort) {
            ABORT_IPU();
            return 0;
        }
    }
    bp = IPU_BP;
    top = IPU_TOP64;
    dec->bits = top;
    dec->bit_count = top < 0 ? ((bp & 0x1f) ? 32 - (bp & 0x1f) : 0) : 32;
    if (IPU_CTRL & IPU_CTRL_ECD) {
        _sceMpegError(dec, "Error code detected(BDEC)");
        cbdma.type = sceMpegCbStopDMA;
        _sceMpegDispatchMpegCallback(dec->mp, &cbdma);
        IPU_CTRL = IPU_CTRL_RST;
        cbdma.type = sceMpegCbRestartDMA;
        _sceMpegDispatchMpegCallback(dec->mp, &cbdma);
        {
            int intr = DIntr();
            D_ENABLEW = D_ENABLER | D_ENABLE_CPND;
            D3_CHCR = 0;
            D_ENABLEW = D_ENABLER & ~D_ENABLE_CPND;
            if (intr) {
                EIntr();
            }
        }
        ok = 0;
        D3_QWC = 0;
    }
    return ok;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void _dualPrimeVector(_sceMpegDecoder *dec, int DMV[][2], int *dmvector, int mvx, int mvy)
{
    if (dec->picture_structure == MPEG_FRAME_PICTURE) {
        if (dec->top_field_first) {
            DMV[0][0] = ((mvx + (mvx > 0)) >> 1) + dmvector[0];
            DMV[0][1] = ((mvy + (mvy > 0)) >> 1) + dmvector[1] - 1;
            DMV[1][0] = ((3 * mvx + (mvx > 0)) >> 1) + dmvector[0];
            DMV[1][1] = ((3 * mvy + (mvy > 0)) >> 1) + dmvector[1] + 1;
        } else {
            DMV[0][0] = ((3 * mvx + (mvx > 0)) >> 1) + dmvector[0];
            DMV[0][1] = ((3 * mvy + (mvy > 0)) >> 1) + dmvector[1] - 1;
            DMV[1][0] = ((mvx + (mvx > 0)) >> 1) + dmvector[0];
            DMV[1][1] = ((mvy + (mvy > 0)) >> 1) + dmvector[1] + 1;
        }
    } else {
        DMV[0][0] = ((mvx + (mvx > 0)) >> 1) + dmvector[0];
        DMV[0][1] = ((mvy + (mvy > 0)) >> 1) + dmvector[1];
        if (dec->picture_structure == MPEG_TOP_FIELD)
            DMV[0][1]--;
        else
            DMV[0][1]++;
    }
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
// formerly: _getMacroblockAddressIncrement
int _mbAddressIncrement(_sceMpegDecoder *dec)
{
    int increment = 0;
    unsigned int code;
    int more;
    unsigned int bits;

    do {
        code = _ipuVdec(dec, VDEC_MBAI);
        switch (code) {
        case MBAI_STUFFING:
            more = 1;
            break;
        case MBAI_ESCAPE:
            more = 1;
            increment += 33;
            break;
        case 0:
            bits = _peepBit(dec, 11);
            if (dec->mpeg2 && bits == MPEG1_STUFFING_CODE) {
                _flushBuf(dec, 11);
                more = 1;
                break;
            }
            _sceMpegError1(dec, "Invalid macroblock_address_increment code(0x%08x)", code);
            dec->error = 1;
            return 1;
        default:
            increment += code;
            more = 0;
            break;
        }
    } while (more);
    return increment;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
// formerly: _pictureData
int _pictureData0(_sceMpegDecoder *dec)
{
    int MBAmax;
    int ret;

    dec->mb_buffer = 0;
    MBAmax = dec->mb_width * dec->mb_height;
    dec->mb_count = 0;
    if (dec->picture_structure != MPEG_FRAME_PICTURE) {
        MBAmax >>= 1;
    }
    do {
        ret = _slice0(dec, MBAmax);
    } while (ret == 1 || ret == 3);
    _waitIpuIdle(dec);
    if (!_waitBdecOut(dec)) {
        if (dec->abort) {
            return 4;
        }
        ret = 2;
    }
    while ((D9_CHCR >> 8) & 1)
        ;
    if (ret == 0) {
        _doMC(dec, dec->mb_buffer == 0);
    }
    if (ret == 1 || ret == 2) {
        _sceMpegError(dec, "= Skip to the next picture =");
    }
    return ret == 0;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int _sliceA0(_sceMpegDecoder *dec, int MBAmax, int *MBA, int *MBAinc, int PMV[2][2][2])
{
    int slice_vertical_position_extension;
    unsigned int code;
    int increment;

    dec->error = 0;
    _nextStartCode(dec);
    code = _peepBit(dec, 32);
    if (code - 0x101 >= 0xaf) {
        _sceMpegError1(dec, "slice_start_code(0x%08x) out of range", code);
        return 2;
    }
    _flushBuf(dec, 32);
    slice_vertical_position_extension = _sliceB(dec);
    increment = _mbAddressIncrement(dec);
    *MBAinc = increment;
    if (dec->error) {
        _sceMpegError(dec, "_sliceA0(): error happens");
        return 1;
    }
    *MBA = (((slice_vertical_position_extension << 7) + (code & 0xff) - 1) * dec->mb_width + increment) - 1;
    *MBAinc = 1;
    dec->dc_reset = 1;
    PMV[1][0][1] = 0;
    PMV[1][0][0] = 0;
    PMV[0][0][1] = 0;
    PMV[0][0][0] = 0;
    PMV[1][1][1] = 0;
    PMV[1][1][0] = 0;
    PMV[0][1][1] = 0;
    PMV[0][1][0] = 0;
    return 0;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int _slice0(_sceMpegDecoder *dec, int MBAmax)
{
    int PMV[2][2][2];
    int motion_vertical_field_select[2][2];
    int dmvector[4];
    int MBA, MBAinc, macroblock_type, motion_type, dct_type;
    int ret;

    MBA = 0;
    MBAinc = 0;

    if ((ret = _sliceA0(dec, MBAmax, &MBA, &MBAinc, PMV)) != 0)
        return ret;
    dec->error = 0;

    for (;;) {
        if (MBA >= MBAmax)
            return 0;

        dec->spr[dec->mb_buffer].empty = 0;
        if (!_waitBdecOut(dec))
            return dec->abort == 0 ? 2 : 4;

        if (MBAinc == 0) {
            if (!_peepBit(dec, 23) || dec->error) {
                dec->error = 0;
                return 3;
            } else {
                MBAinc = _mbAddressIncrement(dec);
                if (dec->error)
                    goto resync;
            }
        }

        if (MBA >= MBAmax) {
            _sceMpegError(dec, "Too many macroblocks in picture");
            return 2;
        }

        if (MBAinc == 1) {
            if (!_decMB0(dec, &macroblock_type, &motion_type, &dct_type, PMV, motion_vertical_field_select,
                         dmvector)) {
resync:
                dec->error = 0;
                return 1;
            }
        } else {
            if (!_skipMB0(dec, PMV, &motion_type, motion_vertical_field_select, &macroblock_type))
                goto fail;
        }

        if (!_motionComp0(dec, MBA, MBAinc, macroblock_type, motion_type, PMV, motion_vertical_field_select,
                                 dmvector)) {
fail:
            dec->error = 0;
            return 2;
        }

        if (MBA)
            _doMC(dec, dec->mb_buffer ^ 1);
        MBA++;
        dec->mb_buffer ^= 1;
        MBAinc--;
    }
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int _skipMB0(_sceMpegDecoder *dec, int PMV[2][2][2], int *motion_type, int mv_field_sel[2][2], int *macroblock_type)
{
    int ok = 1;

    dec->spr[dec->mb_buffer].empty = 1;
    dec->dc_reset = 1;
    if (dec->picture_coding_type == P_TYPE) {
        PMV[1][0][1] = 0;
        PMV[1][0][0] = 0;
        PMV[0][0][1] = 0;
        PMV[0][0][0] = 0;
    }
    if (dec->picture_structure == MPEG_FRAME_PICTURE) {
        *motion_type = MC_FRAME;
    } else {
        *motion_type = MC_FIELD;
        mv_field_sel[0][0] = mv_field_sel[0][1] = dec->picture_structure == MPEG_BOTTOM_FIELD;
    }
    if (dec->picture_coding_type == I_TYPE) {
        _sceMpegError(dec, "skiped macroblock in I picure is not allowed");
        ok = 0;
    }
    *macroblock_type &= ~MB_INTRA;
    return ok;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int _decMB0(_sceMpegDecoder *dec, int *pmacroblock_type, int *pmotion_type, int *pdct_type, int PMV[2][2][2],
            int motion_vertical_field_select[2][2], int *dmvector)
{
    int macroblock_type;
    int motion_vector_count, mv_format, dmv, mvscale, dct_type;

    IPU_CTRL = (IPU_CTRL & ~(7 << IPU_CTRL_PCT_SHIFT)) | (dec->picture_coding_type << IPU_CTRL_PCT_SHIFT);
    macroblock_type = *pmacroblock_type = _ipuVdec(dec, VDEC_MB_TYPE);
    if (macroblock_type == 0) {
        _sceMpegError(dec, "Invalid macroblock_type code: 0");
        dec->error = 1;
        return 0;
    }

    if (macroblock_type & (MB_MOTION_FORWARD | MB_MOTION_BACKWARD)) {
        if (dec->picture_structure == MPEG_FRAME_PICTURE && dec->frame_pred_frame_dct)
            *pmotion_type = MC_FRAME;
        else
            *pmotion_type = _nextBit(dec, 2);
    } else if ((macroblock_type & MB_INTRA) && dec->concealment_motion_vectors) {
        *pmotion_type = (dec->picture_structure == MPEG_FRAME_PICTURE) ? MC_FRAME : MC_FIELD;
    }

    if (dec->picture_structure == MPEG_FRAME_PICTURE) {
        motion_vector_count = (*pmotion_type == MC_FIELD) ? 2 : 1;
        mv_format = (*pmotion_type == MC_FRAME);
    } else {
        mv_format = 0;
        motion_vector_count = (*pmotion_type == MC_16X8) ? 2 : 1;
    }
    dmv = (*pmotion_type == MC_DMV);
    mvscale = (mv_format == 0 && dec->picture_structure == MPEG_FRAME_PICTURE);
    dct_type = (dec->picture_structure == MPEG_FRAME_PICTURE) && (!dec->frame_pred_frame_dct)
                       && (*pmacroblock_type & (MB_INTRA | MB_PATTERN))
                   ? _nextBit(dec, 1)
                   : 0;
    *pdct_type = dct_type;

    if (*pmacroblock_type & MB_QUANT)
        dec->quantiser_scale_code = _nextBit(dec, 5);

    if ((*pmacroblock_type & MB_MOTION_FORWARD) || ((*pmacroblock_type & MB_INTRA) && dec->concealment_motion_vectors)) {
        if (dec->mpeg2)
            _motionVectors(dec, PMV, dmvector, motion_vertical_field_select, 0, motion_vector_count, mv_format,
                           dec->f_code[0][0] - 1, dec->f_code[0][1] - 1, dmv, mvscale);
        else
            _motionVector(dec, PMV[0][0], dmvector, dec->forward_f_code - 1, dec->forward_f_code - 1, 0, 0,
                          dec->full_pel_forward_vector);
    }
    if (dec->error)
        return 0;

    if (*pmacroblock_type & MB_MOTION_BACKWARD) {
        if (dec->mpeg2)
            _motionVectors(dec, PMV, dmvector, motion_vertical_field_select, 1, motion_vector_count, mv_format,
                           dec->f_code[1][0] - 1, dec->f_code[1][1] - 1, 0, mvscale);
        else
            _motionVector(dec, PMV[0][1], dmvector, dec->backward_f_code - 1, dec->backward_f_code - 1, 0, 0,
                          dec->full_pel_backward_vector);
    }
    if (dec->error)
        return 0;

    if ((*pmacroblock_type & MB_INTRA) && dec->concealment_motion_vectors)
        _flushBuf(dec, 1); /* marker bit */

    if (*pmacroblock_type & (MB_INTRA | MB_PATTERN)) {
        receiveDataFromIPU(dec->spr[dec->mb_buffer].dst, 0x300);
        _waitIpuIdle(dec);
        _ipuCommand(dec, IPU_BDEC | ((*pmacroblock_type & MB_INTRA) << 27) | (dec->dc_reset << 26)
                             | (*pdct_type << 25) | (dec->quantiser_scale_code << 16));
    } else {
        dec->spr[dec->mb_buffer].empty = 1;
    }
    dec->dc_reset = 0;
    if (dec->error)
        return 0;

    if (!(*pmacroblock_type & MB_INTRA))
        dec->dc_reset = 1;

    if ((*pmacroblock_type & MB_INTRA) && !dec->concealment_motion_vectors) {
        PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
        PMV[0][1][0] = PMV[0][1][1] = PMV[1][1][0] = PMV[1][1][1] = 0;
    }

    if (dec->picture_coding_type == P_TYPE && !(*pmacroblock_type & (MB_MOTION_FORWARD | MB_INTRA))) {
        PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
        if (dec->picture_structure == MPEG_FRAME_PICTURE)
            *pmotion_type = MC_FRAME;
        else {
            *pmotion_type = MC_FIELD;
            motion_vertical_field_select[0][0] = (dec->picture_structure == MPEG_BOTTOM_FIELD);
        }
    }
    return 1;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void _motionVector(_sceMpegDecoder *dec, int *PMV, int *dmvector, int h_r_size, int v_r_size, int dmv, int mvscale,
                   int full_pel_vector)
{
    int motion_code, motion_residual;

    motion_code = _ipuVdec(dec, VDEC_MOTION_CODE);
    motion_residual = (h_r_size != 0 && motion_code != 0) ? _nextBit(dec, h_r_size) : 0;
    _decodeMotionVector(&PMV[0], h_r_size, motion_code, motion_residual, full_pel_vector);

    if (dmv)
        dmvector[0] = _getDmvector(dec);

    motion_code = _ipuVdec(dec, VDEC_MOTION_CODE);
    motion_residual = (v_r_size != 0 && motion_code != 0) ? _nextBit(dec, v_r_size) : 0;

    if (mvscale)
        PMV[1] >>= 1;

    _decodeMotionVector(&PMV[1], v_r_size, motion_code, motion_residual, full_pel_vector);

    if (mvscale)
        PMV[1] <<= 1;

    if (dmv)
        dmvector[1] = _getDmvector(dec);
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void _ipuCommand(_sceMpegDecoder *dec, unsigned int cmd)
{
    IPU_CMD = cmd;
    dec->ipu_cmd_pending = _invalidatesBits[cmd >> 28];
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
// formerly: _sceMpegWaitIpuIdle
void _waitIpuIdle(_sceMpegDecoder *dec)
{
    int polls = 0;

    while ((IPU_CTRL & (IPU_CTRL_BUSY | IPU_CTRL_ECD)) == IPU_CTRL_BUSY) {
        if (dec->abort) {
            ABORT_IPU();
            break;
        }
        if (polls++ > POLLS_PER_NODATA) {
            _sceMpegDispatchMpegCbNodata(dec->mp);
            polls = 0;
        }
    }
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
// formerly: _ipuWaitResult
static long long _waitIpuIdle64(_sceMpegDecoder *dec)
{
    long long result;
    int polls = 0;

    while ((result = IPU_CMD64) < 0 && !(IPU_CTRL & IPU_CTRL_ECD)) {
        if (dec->abort) {
            ABORT_IPU();
            break;
        }
        if (polls++ > POLLS_PER_NODATA) {
            _sceMpegDispatchMpegCbNodata(dec->mp);
            polls = 0;
        }
    }
    return result;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int _ipuVdec(_sceMpegDecoder *dec, int table)
{
    long long result;
    long long top;
    unsigned int bp;
    int cmd;
    int polls = 0;

    IPU_WAIT(dec);
    cmd = (table << 26) | IPU_VDEC;
    IPU_CMD = cmd;
    dec->ipu_cmd_pending = _invalidatesBits[cmd >> 28];
    while ((result = IPU_CMD64) < 0) {
        if (dec->abort) {
            ABORT_IPU();
            return 0;
        }
        if (polls++ > POLLS_PER_NODATA) {
            polls = 0;
            _sceMpegDispatchMpegCbNodata(dec->mp);
        }
    }
    bp = IPU_BP;
    top = IPU_TOP64;
    dec->bits = top;
    if (top < 0) {
        dec->bit_count = -(bp & 0x1f) & 0x1f;
    } else {
        dec->bit_count = 32;
    }
    dec->error = (int)result == 0;
    return (short)result;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
// formerly: _ipuShowBits
unsigned int _peepBit(_sceMpegDecoder *dec, int n)
{
    if (dec->ipu_cmd_pending || dec->bit_count < n) {
        IPU_WAIT(dec);
        IPU_CMD = IPU_FDEC;
        dec->ipu_cmd_pending = _invalidatesBits[IPU_FDEC >> 28];
        dec->bits = _waitIpuIdle64(dec);
        dec->bit_count = 32;
    }
    return dec->bits >> (32 - n);
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
// formerly: _ipuFlushBits
void _flushBuf(_sceMpegDecoder *dec, int n)
{
    unsigned int cmd;

    IPU_WAIT(dec);
    cmd = n | IPU_FDEC;
    IPU_CMD = cmd;
    dec->ipu_cmd_pending = _invalidatesBits[cmd >> 28];
    dec->bits = _waitIpuIdle64(dec);
    dec->bit_count = 32;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
// formerly: _ipuGetBits
unsigned int _nextBit(_sceMpegDecoder *dec, int n)
{
    unsigned int cmd;
    unsigned int val;

    IPU_WAIT(dec);
    if (dec->ipu_cmd_pending || dec->bit_count < n) {
        IPU_CMD = IPU_FDEC;
        dec->ipu_cmd_pending = _invalidatesBits[IPU_FDEC >> 28];
        dec->bits = _waitIpuIdle64(dec);
    }
    val = dec->bits >> (32 - n);
    dec->bit_count = 32;
    cmd = n | IPU_FDEC;
    IPU_CMD = cmd;
    dec->ipu_cmd_pending = _invalidatesBits[cmd >> 28];
    dec->bits = _waitIpuIdle64(dec);
    return val;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void _nextStartCode(_sceMpegDecoder *dec)
{
    int n;

    _waitIpuIdle(dec);
    n = -(IPU_BP & 7) & 7;
    if (n != 0) {
        _flushBuf(dec, n);
    }
    while (_peepBit(dec, 24) != 1 && !dec->abort) {
        _flushBuf(dec, 8);
    }
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
// formerly: _sliceHeader
int _sliceB(_sceMpegDecoder *dec)
{
    dec->quantiser_scale_code = _nextBit(dec, 5);
    if (_nextBit(dec, 1) != 0) {
        _nextBit(dec, 1);  /* intra_slice */
        _flushBuf(dec, 7); /* reserved_bits */
        _extrainfo(dec);
    }
    return 0;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
// formerly: _sceMpegNextHeader
int _nextHeader(_sceMpegDecoder *dec)
{
    unsigned int code;
    sceMpegCbData cb;

    for (;;) {
        if (dec->abort) {
            return -1;
        }
        _nextStartCode(dec);
        code = _nextBit(dec, 32);
        switch (code) {
        case SEQUENCE_HEADER_CODE:
            _sequenceHeader(dec);
            break;
        case GROUP_START_CODE:
            _groupOfPicturesHeader(dec);
            break;
        case PICTURE_START_CODE:
            _pictureHeader(dec);
            cb.type = sceMpegCbTimeStamp;
            cb.ts.pts = -1;
            cb.ts.dts = -1;
            _sceMpegDispatchMpegCallback(dec->mp, &cb);
            dec->pts = cb.ts.pts;
            dec->dts = cb.ts.dts;
            return dec->picture_coding_type;
        case SEQUENCE_END_CODE:
            return 0;
        }
    }
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void _pictureHeader(_sceMpegDecoder *dec)
{
    int temporal_reference;

    temporal_reference = _nextBit(dec, 10);
    dec->picture_coding_type = _nextBit(dec, 3);
    _nextBit(dec, 16); /* vbv_delay */
    if ((unsigned int)(dec->picture_coding_type - 2) < 2) {
        dec->full_pel_forward_vector = _nextBit(dec, 1);
        dec->forward_f_code = _nextBit(dec, 3);
    }
    if (dec->picture_coding_type == B_TYPE) {
        dec->full_pel_backward_vector = _nextBit(dec, 1);
        dec->backward_f_code = _nextBit(dec, 3);
    }
    _extrainfo(dec);
    _extensionAndUserData(dec);
    _updateTempTackData(dec, temporal_reference);
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void _extensionAndUserData(_sceMpegDecoder *dec)
{
    void (*extension[11])(_sceMpegDecoder *dec) = {
        _unknownExtension,
        _sequenceExtension,
        _sequenceDisplayExtension,
        _quantMatrixExtension,
        _copyrightExtension,
        _sequenceScalableExtension,
        _unknownExtension,
        _pictureDisplayExtension,
        _pictureCodingExtension,
        _pictureSpatialScalableExtension,
        _pictureTemporalScalableExtension,
    };
    unsigned int code;
    unsigned int id;

    _nextStartCode(dec);
    while ((code = _peepBit(dec, 32)) == EXTENSION_START_CODE || code == USER_DATA_START_CODE) {
        if (code == EXTENSION_START_CODE) {
            _flushBuf(dec, 32);
            id = _nextBit(dec, 4);
            id = id > 10 ? 0 : id;
            extension[id](dec);
            _nextStartCode(dec);
        } else {
            _flushBuf(dec, 32);
            _nextStartCode(dec);
        }
    }
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void _pictureCodingExtension(_sceMpegDecoder *dec)
{
    dec->f_code[0][0] = _nextBit(dec, 4);
    dec->f_code[0][1] = _nextBit(dec, 4);
    dec->f_code[1][0] = _nextBit(dec, 4);
    dec->f_code[1][1] = _nextBit(dec, 4);
    IPU_CTRL = (IPU_CTRL & ~(3 << IPU_CTRL_IDP_SHIFT)) | (_nextBit(dec, 2) << IPU_CTRL_IDP_SHIFT);
    dec->picture_structure = _nextBit(dec, 2);
    if (dec->first_picture_structure == 0) {
        dec->first_picture_structure = dec->picture_structure;
    }
    dec->top_field_first = _nextBit(dec, 1);
    dec->frame_pred_frame_dct = _nextBit(dec, 1);
    dec->concealment_motion_vectors = _nextBit(dec, 1);
    IPU_CTRL = (IPU_CTRL & ~(1 << IPU_CTRL_QST_SHIFT)) | (_nextBit(dec, 1) << IPU_CTRL_QST_SHIFT);
    IPU_CTRL = (IPU_CTRL & ~(1 << IPU_CTRL_IVF_SHIFT)) | (_nextBit(dec, 1) << IPU_CTRL_IVF_SHIFT);
    IPU_CTRL = (IPU_CTRL & ~(1 << IPU_CTRL_AS_SHIFT)) | (_nextBit(dec, 1) << IPU_CTRL_AS_SHIFT);
    dec->repeat_first_field = _nextBit(dec, 1);
    _nextBit(dec, 1); /* chroma_420_type */
    dec->progressive_frame = _nextBit(dec, 1);
    if (_nextBit(dec, 1)) { /* composite_display_flag */
        _nextBit(dec, 1);
        _nextBit(dec, 3);
        _nextBit(dec, 1);
        _nextBit(dec, 7);
        _nextBit(dec, 8);
    }
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
// formerly: _extraBitInformation
void _extrainfo(_sceMpegDecoder *dec)
{
    while (_nextBit(dec, 1) != 0) {
        _flushBuf(dec, 8);
    }
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
// formerly: _temporalOrder
void _updateTempTackData(_sceMpegDecoder *dec, int temporal_reference)
{
    int fresh = 0;
    int m = 0;

    if (dec->picture_coding_type != B_TYPE && temporal_reference != 0) {
        if (temporal_reference < 0) {
            fresh = dec->gop_started == 0;
        }
        dec->gop_started = 0;
        m = temporal_reference;
    }
    dec->temporal_order = dec->temporal_base + temporal_reference;
    if (fresh && m >= temporal_reference) {
        dec->temporal_order = dec->temporal_base + temporal_reference + 1024;
    }
    {
        int max = dec->temporal_max;

        if (max < dec->temporal_order)
            max = dec->temporal_order;
        dec->temporal_max = max;
    }
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void _groupOfPicturesHeader(_sceMpegDecoder *dec)
{
    dec->set_broken_link = 0;
    dec->gop_started = 1;
    dec->temporal_base = dec->temporal_max + 1;
    _nextBit(dec, 1); /* time_code: drop_flag, hours, minutes, marker, seconds, pictures */
    _nextBit(dec, 5);
    _nextBit(dec, 6);
    _nextBit(dec, 1);
    _nextBit(dec, 6);
    _nextBit(dec, 6);
    dec->closed_gop = _nextBit(dec, 1);
    dec->broken_link = _nextBit(dec, 1);
    _extensionAndUserData(dec);
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void _quantMatrixExtension(_sceMpegDecoder *dec)
{
    if ((dec->load_intra_quantiser_matrix = _nextBit(dec, 1)) != 0) {
        _waitIpuIdle(dec);
        _ipuCommand(dec, IPU_SETIQ_INTRA);
        _waitIpuIdle(dec);
    }
    if ((dec->load_non_intra_quantiser_matrix = _nextBit(dec, 1)) != 0) {
        _waitIpuIdle(dec);
        _ipuCommand(dec, IPU_SETIQ_NON_INTRA);
        _waitIpuIdle(dec);
    }
    if (_nextBit(dec, 1) != 0) {
        _sceMpegError(dec, "load_chroma_intra_quantizer_matrix == 1");
    }
    if (_nextBit(dec, 1) != 0) {
        _sceMpegError(dec, "load_chroma_non_intra_quantizer_matrix == 1");
    }
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void _pictureDisplayExtension(_sceMpegDecoder *dec)
{
    int i;
    int number_of_frame_center_offsets;

    if (dec->progressive_sequence) {
        if (dec->repeat_first_field) {
            if (dec->top_field_first)
                number_of_frame_center_offsets = 3;
            else
                number_of_frame_center_offsets = 2;
        } else
            number_of_frame_center_offsets = 1;
    } else {
        if (dec->picture_structure != MPEG_FRAME_PICTURE)
            number_of_frame_center_offsets = 1;
        else {
            if (dec->repeat_first_field)
                number_of_frame_center_offsets = 3;
            else
                number_of_frame_center_offsets = 2;
        }
    }

    for (i = 0; i < number_of_frame_center_offsets; i++) {
        dec->frame_center_horizontal_offset[i] = _nextBit(dec, 16);
        _nextBit(dec, 1); /* marker_bit */
        dec->frame_center_vertical_offset[i] = _nextBit(dec, 16);
        _nextBit(dec, 1);
    }
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void _copyrightExtension(_sceMpegDecoder *dec)
{
    _nextBit(dec, 1); /* copyright_flag */
    _nextBit(dec, 8); /* copyright_identifier */
    _nextBit(dec, 1); /* original_or_copy */
    _nextBit(dec, 7); /* reserved */
    _nextBit(dec, 1);
    _nextBit(dec, 20); /* copyright_number_1 */
    _nextBit(dec, 1);
    _nextBit(dec, 22); /* copyright_number_2 */
    _nextBit(dec, 1);
    _nextBit(dec, 22); /* copyright_number_3 */
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int _decPicture(_sceMpegDecoder *dec)
{
    _sceMpegPicture *picture;
    int decoded;

    if (dec->picture_structure == MPEG_FRAME_PICTURE && dec->second_field) {
        _sceMpegError(dec, "odd number of field pictures");
        dec->second_field = 0;
    }
    switch (dec->picture_structure) {
    case MPEG_FRAME_PICTURE:
        picture = dec->slots[0].decode;
        break;
    case MPEG_TOP_FIELD:
        picture = dec->slots[1].decode;
        break;
    case MPEG_BOTTOM_FIELD:
        picture = dec->slots[2].decode;
        break;
    default:
        picture = dec->slots[0].decode;
        _sceMpegError(dec, "unknown picture sutructure");
        break;
    }
    decoded = _pictureData0(dec);
    if (decoded) {
        picture->decoded = 1;
    }
    return decoded;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void _sceMpegOutputFrame(_sceMpegDecoder *dec, int count, int output)
{
    _sceMpegPicture *top, *bottom;

    if (output) {
        if (dec->picture_structure == MPEG_FRAME_PICTURE) {
            _outputFrame(dec, dec->picture_coding_type == B_TYPE ? dec->slots[0].image : dec->slots[0].ref_image,
                         count - 1);
        } else {
            if (dec->picture_coding_type == B_TYPE) {
                top = dec->slots[1].image;
                bottom = dec->slots[2].image;
            } else {
                top = dec->slots[1].ref_image;
                bottom = dec->slots[2].ref_image;
            }
            _outputFieldPair(dec, top, bottom, count - 1);
        }
    }
    if (dec->ptm_state == 1) {
        dec->ptm_state = 2;
    }
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int _updateRefImage(_sceMpegDecoder *dec, int second)
{
    _sceMpegPicture *selected;
    _sceMpegPicture *picture = 0;
    int ready = 0;
    int refs_needed = dec->picture_structure == MPEG_FRAME_PICTURE ? 2 : 4;

    if (dec->picture_coding_type == B_TYPE) {
        dec->slots[0].decode = dec->slots[0].image;
        dec->slots[1].decode = dec->slots[1].image;
        dec->slots[2].decode = dec->slots[2].image;
        if (dec->count_i + dec->count_p >= refs_needed) {
            dec->set_broken_link = 0;
            dec->broken_link = 0;
            dec->closed_gop = 0;
        }
        if ((dec->set_broken_link || dec->broken_link) && !dec->closed_gop) {
            dec->slots[0].ref_image->decoded = 0;
            dec->slots[1].ref_image->decoded = 0;
            dec->slots[2].ref_image->decoded = 0;
        }
        dec->set_broken_link = 0;
        dec->broken_link = 0;
        if (dec->picture_structure == MPEG_FRAME_PICTURE) {
            if (dec->slots[0].ref_image->decoded == 1 || dec->closed_gop) {
                if (dec->slots[0].prev_image->decoded == 1) {
                    ready = 1;
                }
            }
        } else if ((dec->slots[1].ref_image->decoded == 1 && dec->slots[2].ref_image->decoded == 1) || dec->closed_gop) {
            if (dec->slots[1].prev_image->decoded == 1) {
                if (dec->slots[2].prev_image->decoded == 1) {
                    ready = 1;
                }
            }
        }
    } else {
        if (!second) {
            _sceMpegPicture *tmp;

            tmp = dec->slots[0].ref_image;
            dec->slots[0].ref_image = dec->slots[0].prev_image;
            dec->slots[0].prev_image = tmp;
            tmp = dec->slots[1].ref_image;
            dec->slots[1].ref_image = dec->slots[1].prev_image;
            dec->slots[1].prev_image = tmp;
            tmp = dec->slots[2].ref_image;
            dec->slots[2].ref_image = dec->slots[2].prev_image;
            dec->slots[2].prev_image = tmp;
        }
        dec->slots[0].decode = dec->slots[0].prev_image;
        dec->slots[1].decode = dec->slots[1].prev_image;
        dec->slots[2].decode = dec->slots[2].prev_image;
        if (dec->picture_structure == MPEG_FRAME_PICTURE) {
            if (dec->picture_coding_type != P_TYPE || dec->slots[0].ref_image->decoded == 1) {
                ready = 1;
            }
        } else {
            selected = dec->picture_structure == MPEG_TOP_FIELD ? dec->slots[2].prev_image : dec->slots[1].prev_image;
            if (dec->picture_coding_type != P_TYPE || (second && selected->decoded == 1) ||
                (dec->slots[1].ref_image->decoded == 1 && dec->slots[2].ref_image->decoded == 1)) {
                ready = 1;
            }
        }
    }
    switch (dec->picture_structure) {
    case MPEG_FRAME_PICTURE:
        picture = dec->slots[0].decode;
        break;
    case MPEG_TOP_FIELD:
        picture = dec->slots[1].decode;
        break;
    case MPEG_BOTTOM_FIELD:
        picture = dec->slots[2].decode;
        break;
    }
    picture->decoded = 0;
    picture->pts = dec->pts;
    picture->dts = dec->dts;
    picture->picture_coding_type = dec->picture_coding_type;
    picture->picture_structure = dec->picture_structure;
    picture->progressive_sequence = dec->progressive_sequence;
    picture->progressive_frame = dec->progressive_frame;
    picture->top_field_first = dec->top_field_first;
    picture->repeat_first_field = dec->repeat_first_field;
    picture->center_offsets[0] = dec->frame_center_horizontal_offset[0];
    picture->center_offsets[1] = dec->frame_center_horizontal_offset[1];
    picture->center_offsets[2] = dec->frame_center_horizontal_offset[2];
    picture->center_offsets[3] = dec->frame_center_vertical_offset[0];
    picture->center_offsets[4] = dec->frame_center_vertical_offset[1];
    picture->center_offsets[5] = dec->frame_center_vertical_offset[2];
    picture->disp_width = dec->display_h_size;
    picture->disp_height = dec->display_v_size;
    return ready;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int _checkImageBuffer(_sceMpegDecoder *dec, _sceMpegPicture *picture) {
    char message[256];
    int fits;

    if (dec->image_height) {
        fits = dec->image_width >= picture->width && dec->image_height >= picture->height;
    } else {
        fits = dec->image_size >= picture->mb_width * picture->mb_height;
    }
    if (!fits) {
        sprintf(message, "Too small buffer size for %dx%d picture\n", picture->width, picture->height);
        _sceMpegError(dec, message);
    }
    return fits;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void _cpr8(_sceMpegDecoder *dec, _sceMpegPicture *picture) {
    int fields;
    unsigned int src = (unsigned int)picture->base & 0x0FFFFFFF;
    unsigned int dst = dec->image_buff & 0x0FFFFFFF;
    unsigned int out;
    int srcstep, dststep, qwc;
    int f, i, intr;

    if (dec->picture_structure == MPEG_FRAME_PICTURE || dec->image_height == 0) {
        srcstep = picture->mb_height * 384;
        qwc = srcstep >> 4;
        if (dec->image_height) {
            dststep = (dec->image_height >> 4) * 384;
        } else {
            dststep = srcstep;
        }
        fields = 1;
    } else {
        dststep = (dec->image_height >> 4) * 192;
        srcstep = (picture->mb_height >> 1) * 384;
        fields = 2;
        qwc = srcstep >> 4;
    }
    for (f = 0; f < fields; f++) {
        out = dst;
        for (i = 0; i < picture->mb_width; i++) {
            intr = DIntr();
            *(volatile unsigned int *)0x1000D480 = 0;
            *(volatile unsigned int *)0x1000D410 = src;
            *(volatile unsigned int *)0x1000D420 = qwc;
            *(volatile unsigned int *)0x1000D400 = 0x101;
            if (intr) {
                EIntr();
            }
            while (*(volatile unsigned int *)0x1000D400 & 0x100);
            intr = DIntr();
            *(volatile unsigned int *)0x1000D080 = 0;
            *(volatile unsigned int *)0x1000D010 = out;
            *(volatile unsigned int *)0x1000D020 = qwc;
            *(volatile unsigned int *)0x1000D000 = 0x100;
            if (intr) {
                EIntr();
            }
            while (*(volatile unsigned int *)0x1000D000 & 0x100);
            while (*(volatile unsigned int *)0x1000D020);
            out += dststep;
            src += srcstep;
        }
        dst += dec->image_size * 192;
    }
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void _endPicture(_sceMpegDecoder *dec) {
    if (dec->seq_state != 2) {
        dec->seq_state = 2;
        dec->first_frame_no = dec->frame_no;
    }
    dec->stopped = 1;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void _pictureTimeStamp(_sceMpegDecoder *dec, _sceMpegPicture *picture, long *pts, long *dts, long *flags) {
    if (dec->has_pts_gap && picture->pts < 0 && dec->last_pts >= 0) {
        int half = dec->half_field;
        int count = dec->field_count;
        int odd = count & 1;
        int carry = odd & (dec->pts_gap & 1) & (half & 1);
        *pts = dec->last_pts + ((int)((dec->pts_gap * count) >> 1) + carry);
        if (odd & dec->pts_gap) {
            dec->half_field = half + 1;
        }
    } else {
        *pts = picture->pts;
    }
    if (dec->ptm_state == 2 && dec->ptm >= 0) {
        *pts = dec->ptm;
        dec->ptm_state = 0;
        dec->ptm = -1;
    }
    *dts = picture->dts;
    *flags = (long)picture->progressive_sequence << 8 | (long)picture->progressive_frame << 7
           | (long)picture->top_field_first << 6 | (long)picture->repeat_first_field << 5
           | (long)picture->picture_structure << 3 | picture->picture_coding_type;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void _outputFrame(_sceMpegDecoder *dec, _sceMpegPicture *picture, int frameNo) {
    sceMpeg *mp;

    mp = dec->mp;
    _pictureTimeStamp(dec, picture, &mp->pts, &mp->dts, (long *)&mp->flags);
    mp = dec->mp;
    dec->last_pts = mp->pts;
    dec->field_count = _fieldCounts[(int)((long)mp->flags >> 5) & 0xF];
    dec->disp_width = picture->disp_width;
    dec->disp_height = picture->disp_height;
    dec->center_offsets[0] = picture->center_offsets[0];
    dec->center_offsets[1] = picture->center_offsets[1];
    dec->center_offsets[2] = picture->center_offsets[2];
    dec->center_offsets[3] = picture->center_offsets[3];
    dec->center_offsets[4] = picture->center_offsets[4];
    dec->center_offsets[5] = picture->center_offsets[5];
    if (_checkImageBuffer(dec, picture) && picture->decoded == 1) {
        if (dec->rgb32) {
            _csc_storeRefImage(dec, picture);
        } else {
            _cpr8(dec, picture);
        }
        _endPicture(dec);
    }
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void _outputFieldPair(_sceMpegDecoder *dec, _sceMpegPicture *top, _sceMpegPicture *bottom, int frameNo) {
    _sceMpegPicture *first;
    _sceMpegPicture *second;
    int topFirst = 0;

    if (dec->picture_structure == MPEG_BOTTOM_FIELD) {
        first = top;
        second = bottom;
        topFirst = 64;
    } else {
        first = bottom;
        second = top;
    }
    _pictureTimeStamp(dec, first, &dec->mp->pts, &dec->mp->dts, (long *)&dec->mp->flags);
    dec->last_pts = dec->mp->pts;
    dec->field_count = 1;
    _pictureTimeStamp(dec, second, &dec->mp->pts2nd, &dec->mp->dts2nd, (long *)&dec->mp->flags2nd);
    dec->last_pts = dec->mp->pts2nd;
    dec->field_count = 1;
    dec->disp_width = first->disp_width;
    dec->mp->flags |= topFirst;
    dec->mp->flags2nd |= topFirst;
    dec->disp_height = first->disp_height;
    dec->center_offsets[0] = first->center_offsets[0];
    dec->center_offsets[1] = second->center_offsets[1];
    dec->center_offsets[3] = first->center_offsets[3];
    dec->center_offsets[4] = second->center_offsets[4];
    if (_checkImageBuffer(dec, top) && top->decoded == 1 && bottom->decoded == 1) {
        top->mb_height *= 2;
        if (dec->rgb32) {
            _csc_storeRefImage(dec, top);
        } else {
            _cpr8(dec, top);
        }
        top->mb_height >>= 1;
        _endPicture(dec);
    }
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
// formerly: _sprClear
void receiveDataFromIPU(unsigned int addr, int size) {
    int intr = DIntr();
    *(volatile unsigned int *)0x1000B010 = (addr & 0x0FFFFFFF) | 0x80000000;
    *(volatile int *)0x1000B020 = size >> 4;
    *(volatile int *)0x1000B000 = 0x100;
    if (intr) {
        EIntr();
    }
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void _doCSC(_sceMpegDecoder *dec, unsigned int addr, int count) {
    sceMpegCbData cbdata;
    int intr;

    while (*(volatile int *)0x10002010 < 0);
    intr = DIntr();
    *(volatile unsigned int *)0x1000B010 = addr & 0x0FFFFFFF;
    *(volatile unsigned int *)0x1000B020 = count << 6;
    *(volatile unsigned int *)0x1000B000 = 0x100;
    if (intr) {
        EIntr();
    }
    _ipuCommand(dec, count | 0x70000000);
    cbdata.type = sceMpegCbBackground;
    _sceMpegDispatchMpegCallback(dec->mp, &cbdata);
    while ((*(volatile unsigned int *)0x1000B000 >> 8) & 1);
    while (*(volatile int *)0x10002010 < 0);
}

// cc: ee-gcc2.9-991111 -O2 -G0
int _ch3dmaCSC(int chan, MpegCscWork *p)
{
    D_STAT = 0x8;
    p->n = p->n + 1;
    if (D3_QWC != 0 || (D3_CHCR & 0x100) != 0) {
        p->err = 1;
        GH_SYNC();
        GH_EI();
        return 0;
    }
    if (p->n < p->total - 1) {
        D3_MADR = p->madr;
        D3_QWC  = 0xFFC0;
        D3_CHCR = 0x100;
        IPU_CMD = 0x700003FF;
        p->madr = (p->madr + 0xFFC00) & 0x0FFFFFFF;
    } else if (p->n == p->total - 1) {
        p->rem = p->rem - p->n * 1023;
        D3_MADR = p->madr;
        D3_QWC  = p->rem << 6;
        D3_CHCR = 0x100;
        IPU_CMD = p->rem | 0x70000000;
    }
    GH_SYNC();
    GH_EI();
    return 0;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void _doCSC2(_sceMpegDecoder *dec, unsigned int addr, int count)
{
    sceMpegCbData cbdata;
    CscDmaState state;
    int handler;
    int intr;
    unsigned int qwc = 1023 * 64; /* matching construct: decomp-permuter — the first chunk's size set up before the wait */

    state.total = count / 1023 + 1;
    state.done = 0;
    state.count = 0;
    state.remain = count;
    state.addr = (addr + 0xFFC00) & 0x0FFFFFFF;
    while (IPU_CTRL < 0);
    handler = AddDmacHandler2(3, _ch3dmaCSC, 0, &state);
    D_STAT = 8;
    EnableDmac(3);
    intr = DIntr();
    D3_MADR = addr & 0x0FFFFFFF;
    D3_QWC = qwc;
    D3_CHCR = 0x100;
    if (intr) {
        EIntr();
    }
    IPU_CMD = 0x700003FF;
    cbdata.type = sceMpegCbBackground;
    _sceMpegDispatchMpegCallback(dec->mp, &cbdata);
    while (state.count < state.total);
    if (state.done) {
        _sceMpegError(dec, "CSC handler error\n");
    }
    while (IPU_CTRL < 0);
    DisableDmac(3);
    RemoveDmacHandler(3, handler);
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
// formerly: _cscStoreImage
void _csc_storeRefImage(_sceMpegDecoder *dec, _sceMpegPicture *picture) {
    sceMpegCbData cbdata;
    DmaChunk chunk;
    int count = picture->mb_width * picture->mb_height;
    int handler;
    int intr;

    cbdata.type = sceMpegCbStopDMA;
    _sceMpegDispatchMpegCallback(dec->mp, &cbdata);
    if (IPU_CTRL & IPU_CTRL_ECD) {
        IPU_CTRL = IPU_CTRL_RST;
    }
    while (IPU_CTRL < 0);
    _ipuCommand(dec, 0);
    while (IPU_CTRL < 0);
    chunk.addr = (unsigned int)picture->base & 0x0FFFFFFF;
    chunk.qwc = count * 24;
    if (chunk.qwc > 0xFFFF) {
        handler = AddDmacHandler2(DMA_CHAN_IPU_TO, _ch4dma, 0, &chunk);
        D_STAT = 0x10;
        EnableDmac(DMA_CHAN_IPU_TO);
        intr = DIntr();
        D4_MADR = chunk.addr;
        D4_QWC = 0xFFFF;
        D4_CHCR = 0x101;
        if (intr) {
            EIntr();
        }
        chunk.addr = (chunk.addr + 0xFFFF0) & 0x0FFFFFFF;
        chunk.qwc -= 0xFFFF;
        if (count < 1024) {
            _doCSC(dec, dec->image_buff, count);
        } else {
            _doCSC2(dec, dec->image_buff, count);
        }
        DisableDmac(DMA_CHAN_IPU_TO);
        RemoveDmacHandler(DMA_CHAN_IPU_TO, handler);
    } else {
        intr = DIntr();
        D4_MADR = (unsigned int)picture->base & 0x0FFFFFFF;
        D4_QWC = chunk.qwc;
        D4_CHCR = 0x101;
        if (intr) {
            EIntr();
        }
        chunk.qwc = 0;
        if (count < 1024) {
            _doCSC(dec, dec->image_buff, count);
        } else {
            _doCSC2(dec, dec->image_buff, count);
        }
    }
    cbdata.type = sceMpegCbRestartDMA;
    _sceMpegDispatchMpegCallback(dec->mp, &cbdata);
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int sceMpegInit(void) {
    int oldstat;
    oldstat = DIntr();
    *(volatile unsigned int *)0x1000F590 = *(volatile unsigned int *)0x1000F520 | 0x10000;
    *(volatile unsigned int *)0x1000B000 = *(volatile unsigned int *)0x1000B000 & 0xFFFFFEFFU;
    *(volatile unsigned int *)0x1000B400 = *(volatile unsigned int *)0x1000B400 & 0xFFFFFEFFU;
    *(volatile unsigned int *)0x1000F590 = *(volatile unsigned int *)0x1000F520 & 0xFFFEFFFFU;
    if (oldstat != 0) EIntr();
    *(volatile unsigned int *)0x1000B020 = 0;
    *(volatile unsigned int *)0x1000B420 = 0;
    sceIpuInit();
    return 1;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int sceMpegCreate(sceMpeg *mp, unsigned char *work_area, int work_area_size)
{
    _sceMpegDecoder *dec;
    int size;

    memset(work_area, 0, work_area_size);
    dec = (_sceMpegDecoder *)(((unsigned int)work_area + 3) / 4 * 4);
    size = work_area_size - ((unsigned char *)dec - work_area);
    if ((unsigned int)size < sizeof(_sceMpegDecoder)) {
        _sceMpegError(dec, "The size of work area is too small");
        return 0;
    }
    mp->sys = dec;
    _sceMpegAlalcInit(&dec->alalc, (char *)dec + sizeof(_sceMpegDecoder), size - sizeof(_sceMpegDecoder));

    mp->width = 0;
    mp->height = 0;
    mp->frameCount = 0;
    mp->pts = -1;
    mp->dts = -1;
    mp->flags = 0;
    mp->pts2nd = -1;
    mp->dts2nd = -1;
    mp->flags2nd = 0;

    dec->center_offsets[0] = 0;
    dec->center_offsets[1] = 0;
    dec->center_offsets[2] = 0;
    dec->center_offsets[3] = 0;
    dec->center_offsets[4] = 0;
    dec->center_offsets[5] = 0;
    dec->disp_width = 0;
    dec->disp_height = 0;
    dec->first_picture_structure = 0;
    dec->image_buff = 0;
    dec->image_width = 0;
    dec->image_height = 0;
    dec->image_size = 0;
    dec->set_broken_link = 0;
    dec->ptm_state = 0;
    dec->ptm = -1;

    dec->callbacks[sceMpegCbError].func = 0;
    dec->callbacks[sceMpegCbNodata].func = 0;
    dec->callbacks[sceMpegCbStopDMA].func = _sceMpegDefaultStopDMA;
    dec->callbacks[sceMpegCbRestartDMA].func = _sceMpegDefaultRestartDMA;
    dec->callbacks[sceMpegCbBackground].func = 0;
    dec->callbacks[sceMpegCbTimeStamp].func = 0;
    dec->callbacks[sceMpegCbStr].func = 0;

    dec->spare_buffer = _alalcAlloc(dec, &dec->alalc, 2048, 8);
    dec->spare = 0;
    dec->frame_buffers[0] = 0;
    dec->frame_buffers[1] = 0;
    dec->frame_buffers[2] = 0;
    dec->has_pts_gap = 0;
    dec->pts_gap = 0;
    dec->last_pts = -1;
    dec->field_count = 0;
    dec->half_field = 0;
    dec->first_frame_no = 0;
    dec->ni = -1;
    dec->np = -1;
    dec->nb = -1;
    dec->mp = mp;
    dec->rgb32 = 1;
    _initSpr(dec);
    sceMpegReset(mp);
    sceMpegClearRefBuff(mp);

    dec->slots[0].ref_image = &dec->pictures[0];
    dec->slots[0].prev_image = &dec->pictures[1];
    dec->slots[0].image = &dec->pictures[2];
    dec->slots[1].ref_image = &dec->pictures[3];
    dec->slots[1].prev_image = &dec->pictures[4];
    dec->slots[1].image = &dec->pictures[5];
    dec->slots[2].ref_image = &dec->pictures[6];
    dec->slots[2].prev_image = &dec->pictures[7];
    dec->slots[2].image = &dec->pictures[8];
    _sceMpegAlalcSetDynamic(&dec->alalc);

    dec->temporal_max = -1;
    dec->gop_started = 0;
    dec->temporal_base = 0;
    dec->mc_work = SPR + 0x3600;
    return 1;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int sceMpegAddBs(sceMpeg *mp, unsigned char *bs, int size)
{
    _sendDataToIPU(mp->sys, bs, (size + 19) / 16 * 16);
    return 1;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int sceMpegGetPicture(sceMpeg *mp, unsigned int image, int image_size)
{
    _sceMpegDecoder *dec = mp->sys;

    image = (image & 0x0FFFFFFF) | 0x20000000;
    dec->rgb32 = 1;
    dec->image_buff = image;
    dec->image_size = image_size;
    dec->image_height = 0;
    dec->image_width = 0;
    return _getpic(mp);
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int sceMpegGetPictureRAW8(sceMpeg *mp, unsigned int image, int image_size)
{
    _sceMpegDecoder *dec = mp->sys;

    image = (image & 0x0FFFFFFF) | 0x20000000;
    dec->image_size = image_size;
    dec->image_buff = image;
    dec->rgb32 = 0;
    dec->image_height = 0;
    dec->image_width = 0;
    return _getpic(mp);
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int sceMpegGetPictureRAW8xy(sceMpeg *mp, unsigned int image, int mb_width, int mb_height)
{
    _sceMpegDecoder *dec = mp->sys;

    image = (image & 0x0FFFFFFF) | 0x20000000;
    dec->image_buff = image;
    dec->image_height = mb_height << 4;
    dec->image_size = mb_width * mb_height;
    dec->image_width = mb_width << 4;
    dec->rgb32 = 0;
    return _getpic(mp);
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int sceMpegReset(sceMpeg *mp)
{
    _sceMpegDecoder *dec = mp->sys;

    dec->abort = 0;
    dec->is_end = 0;
    dec->ref_count = 0;
    dec->seq_state = 0;
    mp->frameCount = 0;
    dec->first_frame_no = 0;
    dec->last_pts = -1;
    _clearEach(dec);
    dec->frame_no = 0;
    _setMpeg1(dec);
    return 1;
}

// cc: ee-gcc2.96 -O2 -G0
int sceMpegClearRefBuff(sceMpeg *mp)
{
    _sceMpegDecoder *dec = mp->sys;

    if (dec->slots[0].ref_image) {
        dec->slots[0].ref_image->decoded = 0;
    }
    if (dec->slots[1].ref_image) {
        dec->slots[1].ref_image->decoded = 0;
    }
    if (dec->slots[2].ref_image) {
        dec->slots[2].ref_image->decoded = 0;
    }
    if (dec->slots[0].prev_image) {
        dec->slots[0].prev_image->decoded = 0;
    }
    if (dec->slots[1].prev_image) {
        dec->slots[1].prev_image->decoded = 0;
    }
    if (dec->slots[2].prev_image) {
        dec->slots[2].prev_image->decoded = 0;
    }
    return 1;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int _sceMpegDispatchMpegCallback(sceMpeg *mp, sceMpegCbData *cbdata)
{
    _sceMpegDecoder *dec;
    sceMpegCallback callback;
    void *gp;
    int result = 0;

    if (mp != 0 && (dec = mp->sys) != 0) {
        callback = dec->callbacks[cbdata->type].func;
        if (callback != 0) {
            gp = SetGp(dec->callbacks[cbdata->type].gp);
            result = callback(mp, cbdata, dec->callbacks[cbdata->type].data);
            __asm__("move $28, %0" : : "r"(gp));
        }
    }
    return result;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int _sceMpegDispatchMpegCbNodata(sceMpeg *mp)
{
    sceMpegCbData cbdata;

    cbdata.type = sceMpegCbNodata;
    _sceMpegDispatchMpegCallback(mp, &cbdata);
    return 1;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
// formerly: _sceMpegAlalcAlloc
char *_alalcAlloc(_sceMpegDecoder *dec, _sceMpegAlalc *alalc, int size, unsigned int align)
{
    char *p = (char *)(((unsigned int)alalc->cur + align - 1) / align * align);
    char *end = p + size;

    if (alalc->start + alalc->size >= end) {
        alalc->cur = end;
        return p;
    }
    _sceMpegError(dec, "work area size is too small");
    return 0;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int _getpic(sceMpeg *mp)
{
    _sceMpegDecoder *dec = mp->sys;
    int result = 0;
    int type = 1;

    dec->is_end = 0;
    if (dec->image_buff & 0x3F) {
        _sceMpegError1(dec, "image buffer needs to be aligned to 64byte boundary(0x%08x)", dec->image_buff);
        return -1;
    }
    if (dec->abort) {
        scePrintf("Need to re-setup libipu since sceMpegGetPicture was aborted\n");
        return -1;
    }
    dec->stopped = 0;
    do {
        if (result != -1) {
            do {
                type = _nextHeader(dec);
                if (type < 0) {
                    return -1;
                }
                if (type == 0) {
                    break;
                }
                if (dec->picture_structure == dec->first_picture_structure) {
                    break;
                }
            } while (dec->mpeg2);
        }
        switch (type) {
        case 0:
            _sceMpegFlush(mp);
            dec->is_end = 1;
            break;
        case I_TYPE:
            dec->count_b = 0;
            dec->count_p = 0;
            dec->count_i = 0;
            result = _decodeOrSkip(mp, 0, dec->ni);
            dec->count_i++;
            break;
        case P_TYPE:
            result = _decodeOrSkip(mp, dec->count_p, dec->np);
            dec->count_p++;
            break;
        case B_TYPE:
        case D_TYPE:
            result = _decodeOrSkip(mp, dec->count_b, dec->nb);
            dec->count_b++;
            break;
        }
        if (dec->abort) {
            scePrintf("sceMpegGetPicture is aborted\n");
            return -1;
        }
        if (dec->stopped) {
            return 1;
        }
    } while (dec->is_end == 0);
    return 1;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int _decodeOrSkipFrame(sceMpeg *mp, int count, int limit)
{
    _sceMpegDecoder *dec = mp->sys;
    int skipped = 0;
    int result;

    if (limit == -1 || count < limit) {
        if (dec->seq_state == 0) {
            mp->frameCount = 0;
            dec->seq_state = 1;
        }
        result = _updateRefImage(dec, 0);
        result = result && _decPicture(dec);
    } else {
        result = _updateRefImage(dec, 0);
        skipped = 1;
        _sceMpegDispatchMpegCbNodata(mp);
    }
    if (dec->abort) {
        return 0;
    }
    _sceMpegOutputFrame(dec, dec->frame_no, dec->ref_count);
    if (dec->picture_structure != MPEG_FRAME_PICTURE && !skipped) {
        dec->second_field = !dec->second_field;
    }
    mp->frameCount = dec->frame_no - dec->first_frame_no;
    if (dec->second_field == 0) {
        dec->frame_no++;
        dec->ref_count++;
    }
    return result;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int _decodeOrSkip(sceMpeg *mp, int count, int limit)
{
    if (mp->sys->picture_structure != MPEG_FRAME_PICTURE) {
        return _decodeOrSkipField(mp, count, limit);
    }
    return _decodeOrSkipFrame(mp, count, limit);
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int _decodeOrSkipField(sceMpeg *mp, int count, int limit)
{
    _sceMpegDecoder *dec = mp->sys;
    int decode = 0;
    int result;
    int updated;
    int second;

    dec->second_field = 0;
    if (limit == -1 || count < limit) {
        decode = 1;
    }
    if (dec->seq_state == 0) {
        mp->frameCount = 0;
        dec->seq_state = 1;
    }
    if (_updateRefImage(dec, 0) && decode) {
        _decPicture(dec);
    }
    if (dec->abort) {
        return 0;
    }
    dec->second_field = 1;
    if (!_nextHeader(dec)) {
        _sceMpegFlush(mp);
        dec->is_end = 1;
        return 0;
    }
    second = MPEG_TOP_FIELD;
    if (dec->first_picture_structure == MPEG_TOP_FIELD) {
        second = MPEG_BOTTOM_FIELD;
    }
    if (dec->picture_structure != second) {
        return -1;
    }
    updated = 0;
    if (_updateRefImage(dec, 1)) {
        updated = 1;
    }
    result = 0;
    if (updated && decode && _decPicture(dec)) {
        result = 1;
    }
    if (dec->abort) {
        return 0;
    }
    _sceMpegOutputFrame(dec, dec->frame_no, dec->ref_count);
    dec->second_field = 0;
    mp->frameCount = dec->frame_no - dec->first_frame_no;
    dec->frame_no++;
    dec->ref_count++;
    if (!decode) {
        _sceMpegDispatchMpegCbNodata(mp);
    }
    return result;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
int _sceMpegFlush(sceMpeg *mp)
{
    _sceMpegDecoder *dec = mp->sys;
    int flushed = 0;

    if (dec->ref_count != 0 && dec->seq_state != 0) {
        _flushLastPicture(dec);
        flushed = 1;
        mp->frameCount = dec->frame_no - dec->first_frame_no;
        dec->ref_count = 0;
    }
    return flushed;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void _flushLastPicture(_sceMpegDecoder *dec)
{
    int frame_no = dec->frame_no;

    if (dec->second_field) {
        _sceMpegError(dec, "the second field is missing");
    } else if (dec->picture_structure == MPEG_FRAME_PICTURE) {
        _outputFrame(dec, dec->slots[0].prev_image, frame_no - 1);
    } else {
        _outputFieldPair(dec, dec->slots[1].prev_image, dec->slots[2].prev_image, frame_no - 1);
    }
    dec->second_field = 0;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void _initSpr(_sceMpegDecoder *dec)
{
    unsigned int spr = SPR;

    _ipuSetMpeg1(1);
    dec->spr[0].src = spr;
    dec->spr[0].dst = spr + 0x1800;
    dec->spr[1].src = spr + 0x1B00;
    dec->spr[1].dst = spr + 0x3300;
    dec->mb_buffer = 0;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void _clearEach(_sceMpegDecoder *dec)
{
    int intr;

    dec->ipu_cmd_pending = 1;
    dec->dc_reset = 0;
    intr = DIntr();
    *(volatile unsigned int *)0x1000F590 = *(volatile unsigned int *)0x1000F520 | D_ENABLE_SUSPEND;
    *(volatile unsigned int *)0x1000B000 = 0;             /* D3_CHCR: IPU_FROM */
    *(volatile unsigned int *)0x1000B400 = 0;             /* D4_CHCR: IPU_TO */
    *(volatile unsigned int *)0x1000D400 = 0;             /* D9_CHCR: toSPR */
    *(volatile unsigned int *)0x1000F590 = *(volatile unsigned int *)0x1000F520 & ~D_ENABLE_SUSPEND;
    if (intr) {
        EIntr();
    }
    *(volatile unsigned int *)0x1000B020 = 0;             /* D3_QWC */
    *(volatile unsigned int *)0x1000B420 = 0;             /* D4_QWC */
    *(volatile unsigned int *)0x1000D420 = 0;             /* D9_QWC */
    *(volatile unsigned int *)0x10002010 = IPU_CTRL_RST;  /* IPU_CTRL */
    sceIpuSync(0, 0);
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void _sceMpegError1(_sceMpegDecoder *dec, char *format, int value) {
    char message[256];

    sprintf(message, format, value);
    _sceMpegError(dec, message);
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void _sceMpegError(_sceMpegDecoder *dec, char *message) {
    sceMpegCbDataError cbdata;

    if (dec->mp != 0 && dec != 0 && dec->callbacks[sceMpegCbError].func != 0) {
        cbdata.type = sceMpegCbError;
        cbdata.errMessage = message;
        _sceMpegDispatchMpegCallback(dec->mp, (sceMpegCbData *)&cbdata);
    } else {
        _ErrMessage(message);
    }
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void _sendDataToIPU(_sceMpegDecoder *dec, unsigned char *data, int size)
{
    unsigned long long *tag = (unsigned long long *)(((unsigned int)dec->ipu_tags + 15) >> 4 << 4);
    unsigned long long *first = tag;
    int intr;

    while (size > 0) {
        int chunk = size < MAX_TRANSFER_BYTES ? size : MAX_TRANSFER_BYTES;
        unsigned long long addr = (unsigned int)data & 0x0FFFFFFF;
        unsigned long long ref = DMA_TAG_REF;
        int qwc = (chunk + 15) / 16;
        unsigned long long id;

        size -= chunk;
        id = size ? ref : 0;
        *tag = (addr << 32) | (id << 28) | (unsigned int)qwc;
        __asm__("sync");
        data += chunk;
        tag += 2;
    }
    FlushCache(0);
    intr = DIntr();
    D4_TADR = (unsigned int)first & 0x0FFFFFFF;
    D4_QWC = 0;
    D4_CHCR = DMA_CHCR_CHAIN_START;
    if (intr) {
        EIntr();
    }
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void _sequenceHeader(_sceMpegDecoder *dec) {
    unsigned int bits;

    dec->first_picture_structure = 0;
    bits = _nextBit(dec, 32);
    dec->h_size = bits >> 20;
    dec->v_size = (bits >> 8) & 0xfff;
    if (dec->v_size > 2800) _sceMpegError(dec, "vertical size > 2800");
    bits = _nextBit(dec, 30);
    dec->bit_rate = bits >> 12;
    dec->vbv_buffer_size = (bits >> 1) & 0x3ff;
    if ((dec->load_intra_quantiser_matrix = _nextBit(dec, 1)) != 0) {
        _waitIpuIdle(dec);
        _ipuCommand(dec, IPU_SETIQ_INTRA);
        _waitIpuIdle(dec);
    } else {
        _setDefaultQM(dec, IPU_SETIQ_INTRA, _defaultIntraMatrix);
    }
    if ((dec->load_non_intra_quantiser_matrix = _nextBit(dec, 1)) != 0) {
        _waitIpuIdle(dec);
        _ipuCommand(dec, IPU_SETIQ_NON_INTRA);
        _waitIpuIdle(dec);
    } else {
        _setDefaultQM(dec, IPU_SETIQ_NON_INTRA, _defaultNonIntraMatrix);
    }
    _extensionAndUserData(dec);
    _initSeq(dec->mp);
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void _setFieldPointers(_sceMpegPicture *p0, _sceMpegPicture *p1, _sceMpegPicture *p2, _sceMpegPicture *p3,
                       _sceMpegPicture *p4, _sceMpegPicture *p5, _sceMpegPicture *p6, _sceMpegPicture *p7,
                       _sceMpegPicture *p8, char *buffer0, char *buffer1, char *buffer2, int width, int height)
{
    p0->base = _uncached(buffer0);
    p1->base = _uncached(buffer1);
    p2->base = _uncached(buffer2);
    p3->base = _uncached(buffer0);
    p4->base = _uncached(buffer1);
    p5->base = _uncached(buffer2);
    p6->base = _uncached(buffer0 + width * height / 512 * 384);
    p7->base = _uncached(buffer1 + width * height / 512 * 384);
    p8->base = _uncached(buffer2 + width * height / 512 * 384);
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
// formerly: _loadQuantMatrix
void _setDefaultQM(_sceMpegDecoder *dec, unsigned int command, unsigned char *matrix) {
    sceMpegCbData cbdata;
    int intr;

    cbdata.type = sceMpegCbStopDMA;
    _sceMpegDispatchMpegCallback(dec->mp, &cbdata);
    _waitIpuIdle(dec);
    *(volatile unsigned int *)0x10002000 = 0;
    _waitIpuIdle(dec);
    intr = DIntr();
    *(volatile unsigned int *)0x1000B410 = (unsigned int)matrix & 0x0FFFFFFF;
    *(volatile unsigned int *)0x1000B420 = 4;
    *(volatile unsigned int *)0x1000B400 = 0x101;
    if (intr) {
        EIntr();
    }
    _ipuCommand(dec, command);
    _waitIpuIdle(dec);
    cbdata.type = sceMpegCbRestartDMA;
    _sceMpegDispatchMpegCallback(dec->mp, &cbdata);
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void _sequenceExtension(_sceMpegDecoder *dec) {
    unsigned int bits;
    unsigned int profileLevel, bitRateExt, hSizeExt, vSizeExt, vbvExt;

    dec->mpeg2 = 1;
    _ipuSetMpeg1(0);
    bits = _nextBit(dec, 28);
    bitRateExt = (bits >> 1) & 0xfff;
    dec->chroma_format = (bits >> 17) & 3;
    vSizeExt = (bits >> 13) & 3;
    hSizeExt = (bits >> 15) & 3;
    if (dec->chroma_format != 1) _sceMpegError(dec, "_chroma_format needs to be 1: 420");
    dec->progressive_sequence = (bits >> 19) & 1;
    profileLevel = bits >> 20;
    vbvExt = _nextBit(dec, 16) >> 8;
    if (profileLevel != 0x48 && profileLevel != 0x58 && profileLevel != 0x44) {
        _sceMpegError(dec, "Unsupported profile/level");
    }
    dec->h_size = (hSizeExt << 12) | (dec->h_size & 0xfff);
    dec->v_size = (vSizeExt << 12) | (dec->v_size & 0xfff);
    dec->bit_rate += bitRateExt << 18;
    dec->vbv_buffer_size += vbvExt << 10;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void _sequenceDisplayExtension(_sceMpegDecoder *dec) {
    _nextBit(dec, 3); /* video_format */
    if (_nextBit(dec, 1)) {
        _nextBit(dec, 8); /* colour_primaries */
        _nextBit(dec, 8); /* transfer_characteristics */
        dec->matrix_coefficients = _nextBit(dec, 8);
    }
    dec->display_h_size = _nextBit(dec, 14);
    _nextBit(dec, 1); /* marker_bit */
    dec->display_v_size = _nextBit(dec, 14);
}

// cc: ee-gcc2.96 -O2 -G0
void calcNumberOfFrameCentreOffsets(SndObj *o)
{
    if (o->f48 == 1 || o->f118 == 1 || o->f118 == 2) {
        o->state = 1;
    } else if (o->f134 == 1) {
        o->state = 3;
    } else {
        o->state = 2;
    }
}

// cc: ee-gcc2.96 -O2 -G0
int mwPlyCalcWorkCompo(int *a0) {
    int s1;
    int v0;
    s1 = func_00346C10(*(int *)((char *)a0 + 0x8), *(int *)((char *)a0 + 0xC));
    v0 = MWSFTAG_IsUseAinfSj((int)a0);
    if (v0 == 1) {
        s1 = 0x20000 + s1;
    }
    return s1;
}

// cc: ee-gcc2.96 -O2 -G0
int mwPlyCalcWorkCprmSfd(void *p)
{
    if (p == 0) {
        MWSFSVM_Error(D_004571D8);
        return 0;
    }
    return mwPlyCalcWorkSfd() + mwPlyCalcWorkCompo(p);
}

// cc: ee-gcc2.96 -O2 -G0
void mwPlySetMallocFn(void *fn1, void *fn2, void *obj)
{
    W *w;

    w = GetD003EC7E0_3452B0();
    w->alloc = fn1;
    w->freep = fn2;
    w->obj = obj;
}

// cc: ee-gcc2.96 -O2 -G0
void *mwPlyGetAdxtHn(MwsfdPly *ply) {
    if (!MWSFD_IsEnableHndl(ply)) {
        MWSFSVM_Error("E1122639: mwPlyGetAdxtHn: handle is invalid.");
        return 0;
    }
    return MWSFD_GetAdxtHn(ply);
}

// cc: ee-gcc2.96 -O2 -G0
void mwPlyCalcYccPlane(int a, int b, int c, Dst *out)
{
    Src tmp;

    SFD_CalcYccPlane(a, b, c, &tmp);
    mwl_convYccPlaneFromSFD(&tmp, out);
}

// cc: ee-gcc2.96 -O2 -G0
int mwPlyGetNumRemainFrm(MwsfdPly *ply)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(E409171_mwPlyGetNumRemainFrm_inv_hn);
        return 0;
    }
    return SFD_GetNumRemainFrm(mwPlyGetSfdHn(ply));
}

// cc: ee-gcc2.96 -O2 -G0
void mwPlyResetSfdFx(MwsfdInitPrm *iprm)
{
    if (mwsfd_init_cnt != 0) {
        mwsfd_init_cnt = 0;
        mwPlyInitSfdFx(iprm);
    }
}

// cc: ee-gcc2.96 -O2 -G0
int mwPlySfdStandby(MwsfdPly *ply)
{
    int err = SFD_Standby(ply->sfd);

    if (err != 0) {
        MWSFLIB_SetErrCode(-311);
        MWSFSVM_Error("E20010703F mwPlySfdStandby: ");
        err = -311;
    }
    return err;
}

// cc: ee-gcc2.96 -O2 -G0
int mwPlySfdStart(MwsfdPly *ply)
{
    int err = SFD_Start(ply->sfd);

    if (err != 0) {
        MWSFLIB_SetErrCode(-307);
        MWSFSVM_Error("E20010703G mwPlySfdStart: ");
        err = -307;
    }
    return err;
}

// cc: ee-gcc2.96 -O2 -G0
void mwPlySfdAddWritePtr(MwsfdPly *ply, int len1, int len2)
{
    void *sfd = ply->sfd;

    if (len1 >= 0) {
        SFD_AddWritePtr(sfd, len1, len2);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void mwPlyChkSupply(MwsfdPly *ply)
{
    void *stm = ply->stm;
    void *sfd = ply->sfd;

    if (stm != 0 && MWSTM_GetStat(stm) == 3) {
        SFD_TermSupply(sfd);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void *mwPlyGetAdxtHn(MwsfdPly *ply) {
    if (!MWSFD_IsEnableHndl(ply)) {
        MWSFSVM_Error("E1122639: mwPlyGetAdxtHn: handle is invalid.");
        return 0;
    }
    return MWSFD_GetAdxtHn(ply);
}

// cc: ee-gcc2.96 -O2 -G0
int mwPlyGetNumDropFrm(MwsfdPly *ply) {
    int numSkipDec;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E202232: mwPlyGetNumDropFrm: handle is invalid.");
        return 0;
    }
    numSkipDec = mwPlyGetNumSkipDec(ply);
    return numSkipDec + mwPlyGetNumSkipDisp(ply);
}

// cc: ee-gcc2.96 -O2 -G0
void mwPlySetAsync(MwsfdPly *ply, int on) {
    void *sfd = ply->sfd;

    if (on == 0) {
        SFD_SetCond(sfd, SFD_COND_SYNC_MODE, 0);
        return;
    }
    if (ply->cre.type == 1) {
        SFD_SetCond(sfd, SFD_COND_SYNC_MODE, 2);
        return;
    }
    SFD_SetCond(sfd, SFD_COND_SYNC_MODE, 1);
}

// cc: ee-gcc2.96 -O2 -G0
int mwPlyGetNumIbufRoom(MwsfdPly *ply) {
    SfdBufStat stat;

    SFD_GetWritePtr(ply->sfd, &stat);
    return stat.ck0.len + stat.ck1.len;
}

// cc: ee-gcc2.96 -O2 -G0
void *mwPlyGetAdxtHn(MwsfdPly *ply) {
    if (!MWSFD_IsEnableHndl(ply)) {
        MWSFSVM_Error("E1122639: mwPlyGetAdxtHn: handle is invalid.");
        return 0;
    }
    return MWSFD_GetAdxtHn(ply);
}

// cc: ee-gcc2.96 -O2 -G0
int mwSfdGetOutPan(MwsfdPly *ply, int channel) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122608 mwSfdGetOutPan: handle is invalid.");
        return 0;
    }
    return MWSFRNA_GetOutPan(ply, channel);
}

// cc: ee-gcc2.96 -O2 -G0
void mwPlySetNeverSkip(MwsfdPly *ply, int on) {
    void *sfd = ply->sfd;

    if (on == 1) {
        SFD_SetCond(sfd, 39, 1);
        return;
    }
    SFD_SetCond(sfd, 39, 0);
}

// cc: ee-gcc2.96 -O2 -G0
void mwPlyEntryDecExecCb(MwsfdPly *ply, int value) {
    void *sfd = ply->sfd;

    if (ply != 0) {
        SFD_SetCond(sfd, 36, value);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void mwPlyEntryDecSkipCb(MwsfdPly *ply, int value) {
    void *sfd = ply->sfd;

    if (ply != 0) {
        SFD_SetCond(sfd, 37, value);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void mwPlySetEmptyBpicSkip(MwsfdPly *ply, int mode) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122627: mwPlySetEmptyBpicSkip: handle is invalid.");
        return;
    }
    SFD_SetCond(mwPlyGetSfdHn(ply), SFD_COND_EMPTY_BPIC_SKIP, mode != 1);
}

// cc: ee-gcc2.96 -O2 -G0
void mwPlySetSpeed(MwsfdPly *ply, int speed) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E302251: mwPlySetSpeed: handle is invalid.");
        return;
    }
    SFD_SetSpeed(mwPlyGetSfdHn(ply), speed);
}

// cc: ee-gcc2.96 -O2 -G0
void SCRFuncSetCreateTempAttain(void *actor, int enabled)
{
    setCreateTempAttain(getSCRDataCtrlWork(actor), enabled);
}

// cc: ee-gcc2.96 -O2 -G0
int mwPlyGetNumRemainFrm(MwsfdPly *ply)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(E409171_mwPlyGetNumRemainFrm_inv_hn);
        return 0;
    }
    return SFD_GetNumRemainFrm(mwPlyGetSfdHn(ply));
}

// cc: ee-gcc2.96 -O2 -G0
void mwPlyFxGetOutBufPitchHeight(MwsfdPly *ply, int *width, int *height)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E307092: mwPlyFxGetOutBufPitchHeight: handle is invalid.");
        return;
    }
    SFX_GetOutBufSize(MWSFSFX_GetSfxHn(ply), width, height);
}

// cc: ee-gcc2.96 -O2 -G0
void mwPlySetSpeed(MwsfdPly *ply, int speed) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E302251: mwPlySetSpeed: handle is invalid.");
        return;
    }
    SFD_SetSpeed(mwPlyGetSfdHn(ply), speed);
}

// cc: ee-gcc2.96 -O2 -G0
int mwPlyGetNumRemainFrm(MwsfdPly *ply)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(E409171_mwPlyGetNumRemainFrm_inv_hn);
        return 0;
    }
    return SFD_GetNumRemainFrm(mwPlyGetSfdHn(ply));
}

// cc: ee-gcc2.96 -O2 -G0
void mwPlySetSpeed(MwsfdPly *ply, int speed) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E302251: mwPlySetSpeed: handle is invalid.");
        return;
    }
    SFD_SetSpeed(mwPlyGetSfdHn(ply), speed);
}

// cc: ee-gcc2.96 -O2 -G0
int mwPlyGetNumRemainFrm(MwsfdPly *ply)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(E409171_mwPlyGetNumRemainFrm_inv_hn);
        return 0;
    }
    return SFD_GetNumRemainFrm(mwPlyGetSfdHn(ply));
}

// cc: ee-gcc2.96 -O2 -G0
int mwPlyFxSetLumiPrm(void *h, int a, int b, int c)
{
    void *p;

    p = func_00346C48(h);
    return Forward36CC80_35FD58(p, a, b, c == 1);
}

// cc: ee-gcc2.96 -O2 -G0
void mwPlySetSpeed(MwsfdPly *ply, int speed) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E302251: mwPlySetSpeed: handle is invalid.");
        return;
    }
    SFD_SetSpeed(mwPlyGetSfdHn(ply), speed);
}

// cc: ee-gcc2.96 -O2 -G0
int mwPlyGetNumRemainFrm(MwsfdPly *ply)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(E409171_mwPlyGetNumRemainFrm_inv_hn);
        return 0;
    }
    return SFD_GetNumRemainFrm(mwPlyGetSfdHn(ply));
}

// cc: ee-gcc2.96 -O2 -G0
void mwPlyReleaseLp(MwsfdPly *ply)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122631: mwPlyReleaseLp: handle is invalid.");
        return;
    }
    mwPlySetLpFlg(ply, 0);
    mwPlyReleaseSeamless(ply);
}

// cc: ee-gcc2.96 -O2 -G0
void mwPlyReleaseSeamless(MwsfdPly *ply)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122635: mwPlyReleaseSeamless: handle is invalid.");
        return;
    }
    mwPlyLinkStm(ply, 0);
}

// cc: ee-gcc2.96 -O2 -G0
void mwPlyStartAfsLp(MwsfdPly *ply, int patid, int fid)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122632: mwPlyStartAfsLp: handle is invalid.");
        return;
    }
    LSC_Stop(ply->lsc);
    mwPlyEntryAfs(ply, patid, fid);
    mwPlySetLpFlg(ply, 1);
    mwPlyStartSeamless(ply);
}

// cc: ee-gcc2.96 -O2 -G0
char *mwPlyGetSlFname(MwsfdPly *ply, int no)
{
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error("E1122637: mwPlyGetSlFname: handle is invalid.");
        return 0;
    }
    if (no < mwPlyGetNumSlFiles(ply)) {
        if (no < 0) {
            MWSFSVM_Error("E10821B : Invalid value of stm_no : %d", no);
            return 0;
        }
        return MWSFLSC_GetStmFname(ply, MWSFLSC_GetStmId(ply, no));
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int mwlSfdSleepDecSvr(void *h)
{
    Forward3462D8_3466C0();
    MWSFD_SetReqSvrBdrHn(h, 1);
    Forward33BBD8_348C78();
    MWSFD_SetReqSvrBdrHn(h, 0);
    Forward346368_3466D8();
    return MWSFSVR_CheckForceSvrBdr(h);
}

// cc: ee-gcc2.96 -O2 -G0
int iosDeleteSema(int sema)
{
    LoaderSysDeleteExternalSemaList(sema);
    return DeleteSema(sema);
}

// cc: ee-gcc2.96 -O2 -G0
int iosDeleteSema(int sema)
{
    LoaderSysDeleteExternalSemaList(sema);
    return DeleteSema(sema);
}

// cc: ee-gcc2.96 -O2 -G0
int SCRDeleteAllActiveScriptAnimationObj(void)
{
    allArrowRelease();
    DeleteAllActiveScriptAnimationObj();
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int getFIFOindex(void *a0, int addr) {
    char *f = (char *)a0;
    int end = ((*(int *)(f + 0x8) << 4) + *(int *)(f + 0x4) + 0x10) & 0x0FFFFFFF;
    if (addr == end) return 0;
    return (addr - *(int *)(f + 0x0)) / 0x800;
}

// cc: ee-gcc2.96 -O2 -G0
int viBufReset(ViBuf *b)
{
    ViEnt *e;
    int i;
    unsigned int madr;
    unsigned int tadr;
    volatile unsigned int *qwc;

    b->active = 1;
    b->rd = 0;
    b->rdofs = 0;
    b->wr = 0;
    b->f58 = 0;
    b->f5C = 0;
    i = 0;
    if (b->nent > 0) {
        e = (ViEnt *) b->ent;
        do {
            e->f10 = 0;
            e->f14 = 0;
            e->tag = -1;
            e->tag2 = -1;
            i++;
            e++;
        } while (i < b->nent);
    }
    for (i = 0; i < b->nblk; i++) {
        scTag2((char *) b->tagp + i * 16,
               ((i << 11) + b->base) & 0x0FFFFFFF, 3, 0x80);
    }
    scTag2((char *) b->tagp + i * 16, b->tagp & 0x0FFFFFFF, 2, 0);
    qwc = (volatile unsigned int *) 0x1000B420;
    madr = b->base & 0x0FFFFFFF;
    tadr = b->tagp & 0x0FFFFFFF;
    *qwc = 0;
    D4_MADR = madr;
    D4_TADR = tadr;
    func_00355880(5);
    return 1;
}

// cc: ee-gcc2.96 -O2 -G0
int viBufBeginPut(ViBuf *b, unsigned char **d0, int *n0,
                  unsigned char **d1, int *n1)
{
    int ofs;
    int n;
    int m;
    int t;
    int rd;
    int rdofs;
    int wr;
    int size;
    int nblk;
    unsigned char *base;

    WaitSema(b->sema);
    rd = b->rd;
    rdofs = b->rdofs;
    wr = b->wr;
    size = b->size;
    nblk = b->nblk;
    ofs = (((rd + rdofs) << 11) + wr) % size;
    t = ((nblk - rdofs) << 11) - 0x1000;
    m = t - wr;
    n = size - ofs;
    if (n >= m) {
        *n0 = m;
        *d0 = b->base + ofs;
        *d1 = 0;
        *n1 = 0;
    } else {
        *n0 = n;
        base = b->base;
        *d0 = base + ofs;
        *d1 = base;
        *n1 = m - (b->size - ofs);
    }
    return SignalSema(b->sema);
}

// cc: ee-gcc2.96 -O2 -G0
void viBufEndPut(ViBuf *self, int n)
{
    WaitSema(self->sema);
    self->wOffset += n;
    self->total += n;
    SignalSema(self->sema);
}

// cc: ee-gcc2.96 -O2 -G0
int viBufUnput(ViBuf *b, int n)
{
    WaitSema(b->sema);
    b->wr -= n;
    b->total -= n;
    if (b->wr < 0) {
        for (;;) {
        }
    }
    SignalSema(b->sema);
    return n;
}

// cc: ee-gcc2.96 -O2 -G0
int viBufAddDMA(ViBuf *b)
{
    int flag = 0;
    unsigned int chcr;
    unsigned int madr;
    int idx;
    int cnt;
    int cur;
    int q;
    int id;
    int nb;
    int i;
    int prev;

    WaitSema(b->sema);
    if (b->active == 0) {
        SignalSema(b->sema);
        return 0;
    }
    func_00355880(5);
    chcr = D4_CHCR;
    madr = D4_MADR;
    idx = getFIFOindex(b, madr);
    cnt = (idx + b->nblk - b->rd) % b->nblk;
    b->rd = (b->rd + cnt) % b->nblk;
    b->rdofs = b->rdofs - cnt;
    q = (b->rd + b->rdofs) % b->nblk;
    nb = b->wr / 0x800;
    b->wr = b->wr % 0x800;
    if (nb > 0) {
        prev = (b->rd + b->rdofs + b->nblk - 1) % b->nblk;
        flag = 1;
        scTag2((char *) b->tagp + prev * 16, b->base + (prev << 11), 3, 0x80);
    }
    cur = q;
    for (i = 0; i < nb; i++) {
        id = (i != nb - 1) ? 3 : 0;
        scTag2((char *) b->tagp + cur * 16, b->base + (cur << 11), id, 0x80);
        cur = (cur + 1) % b->nblk;
    }
    b->rdofs = b->rdofs + nb;
    if (b->rdofs != 0) {
        if (flag != 0) {
            chcr = (chcr & 0x0FFFFFFF) | 0x30000000;
        }
        func_00355880(chcr | 0x100);
    }
    SignalSema(b->sema);
    return 1;
}

// cc: ee-gcc2.96 -O2 -G0
int viBufRestartDMA(IpuFifo *f)
{
    unsigned int ctrl;
    unsigned int cur;
    unsigned int base;
    unsigned int madr;
    unsigned int qwc;
    unsigned int addr;
    unsigned int tag;
    unsigned int bp;
    int k;
    int ifc;
    int fp;
    int n;
    int sz;
    int id;
    int i0;
    int i1;

    WaitSema(f->sema);
    ctrl = f->ctrl;
    cur = f->cur;
    ifc = (ctrl >> 8) & 0xF;
    fp = (ctrl >> 16) & 3;
    k = fp + ifc;
    madr = cur - k * 16;
    qwc = f->f24 + k;
    bp = ctrl & 0x7F;
    addr = f->f20;
    tag = f->tag | 0x100;
    if (madr < f->base) {
        sz = f->n << 11;
        addr = f->phys & 0x0FFFFFFF;
        qwc = (f->base - madr) >> 4;
        madr += sz;
        if (cur == f->base || cur == f->base + sz)
            id = 0;
        else
            id = 3;
        tag = (f->tag & 0x0FFFFFFF) | (id << 28) | 0x100;
        if ((f->n - f->idx) % f->n < 0 || (f->n - f->idx) % f->n >= f->count) {
            f->idx = f->n - 1;
            f->count = f->count + 1;
        }
    } else {
        i0 = getFIFOindex(f, cur);
        i1 = getFIFOindex(f, madr);
        if (i0 != i1) {
            unsigned int a;
            int id2;
            unsigned int b;
            n = f->n;
            base = f->base;
            a = base + (f->cur - base) % (unsigned int)(n << 11);
            b = base + (((f->idx + f->count) % n) << 11);
            qwc = (base + (i0 << 11) - madr) >> 4;
            addr = ((i0 << 4) + f->phys) & 0x0FFFFFFF;
            id2 = 3;
            if (a == b)
                id2 = 0;
            tag = (f->tag & 0x0FFFFFFF) | (id2 << 28) | 0x100;
            if ((i1 + n - f->idx) % n < 0 || (i1 + n - f->idx) % n >= f->count) {
                f->idx = i1;
                f->count = f->count + 1;
            }
        }
    }
    if (f->f2C != 0 && f->f30 != 0) {
        D3_MADR = f->f2C;
        D3_QWC = f->f30;
        setD3_CHCR(f->f34 | 0x100);
    }
    while (IPU_CTRL < 0)
        ;
    IPU_CMD = bp;
    while (IPU_CTRL < 0)
        ;
    D4_MADR = madr;
    D4_TADR = addr;
    D4_QWC = qwc;
    if (f->count != 0)
        func_00355880(tag);
    IPU_CTRL = f->f3C;
    f->f44 = 1;
    SignalSema(f->sema);
    return 1;
}

// cc: ee-gcc2.96 -O2 -G0
int viBufDelete(ViBuf *b)
{
    func_00355880(5);
    D4_QWC = 0;
    D4_MADR = 0;
    D4_TADR = 0;
    DeleteSema(b->sema);
    return 1;
}

// cc: ee-gcc2.96 -O2 -G0
void viBufFlush(int *a0) {
    WaitSema(a0[16]);
    a0[5] = ((a0[5] + 0x803) / 0x800) * 0x800;
    SignalSema(a0[16]);
}

// cc: ee-gcc2.96 -O2 -G0
inline int copy2area(char *dst0, int n0, char *dst1, int n1, char *src0, int m0, char *src1, int m1)
{
    int b = m0 + m1;
    if (n0 + n1 < b) {
        return 0;
    }
    if (m0 >= n0) {
        memcpy(dst0, src0, n0);
        memcpy(dst1, src0 + n0, m0 - n0);
        memcpy(dst1 + m0 - n0, src1, m1);
    } else if (m1 >= n0 - m0) {
        memcpy(dst0, src0, m0);
        memcpy(dst0 + m0, src1, n0 - m0);
        memcpy(dst1, src1 + n0 - m0, m1 - (n0 - m0));
    } else {
        memcpy(dst0, src0, m0);
        memcpy(dst0 + m0, src1, m1);
    }
    return b;
}

// cc: ee-gcc2.96 -O2 -G0
int iosDeleteSema(int sema)
{
    LoaderSysDeleteExternalSemaList(sema);
    return DeleteSema(sema);
}

// cc: ee-gcc2.96 -O2 -G0
void ResetObject(LayoutObj *obj)
{
    ForceUnparentLayoutObj(obj);
    CallLayoutObjDebugResetFunc(obj);
    ResetCharacterObj(obj);
}

// cc: ee-gcc2.96 -O2 -G0
void initLibWork(int n, char *w) {
    int i;
    for (i = 0; i < n; i++) {
        Obj35D0_ClearFields_0_4_8_C_D728(w + i * 16);
    }
}

// cc: ee-gcc2.96 -O2 -G0
int isEffectiveVer(char *o)
{
    if (isEffectiveObj(o) == 0) return 0;
    if (*(int *)(o + 0xC) == 0x6B) goto ok;
    if (*(int *)(o + 0xC) < 0x6E) return 0;
ok:
    return 1;
}

// cc: ee-gcc2.96 -O2 -G0
int isEffectiveObj(Obj *o)
{
    int lo;
    int r;

    lo = (o->stat < -1);
    do { } while (0);
    r = (o->stat < 2);
    if (r) {
        r = 0;
        if (lo == 0) goto out;
    }
    r = 1;
out:
    return r;
}

// cc: ee-gcc2.96 -O2 -G0
Elem *searchStmId(void *sfh, int id)
{
    Elem *found;
    Elem *p;
    char *base;
    int i;

    found = 0;
    for (i = 0; i < 26; i++) {
        base = (char *)sfh + i * 64;
        p = (Elem *)(base + 0x180);
        if (p->id == id) {
            found = p;
            break;
        }
    }
    return found;
}

// cc: ee-gcc2.96 -O2 -G0
int getToolVer(char *str, int *maj, int *min)
{
    char *p;

    p = strstr(str, D_00459C48);
    if (p == 0) return 0;
    convAsciiToDigit(convAsciiToDigit(p + 4, maj) + 1, min);
    return 1;
}

// cc: ee-gcc2.96 -O2 -G0
char *convAsciiToDigit(char *a0, int *a1)
{
	int n;
	int c;

	n = 0;
	c = *a0;
	if (c == '.')
		goto out;
	if (c == ' ' || c == 0 || (unsigned int)(c - '0') >= 0xA)
		goto out;
	for (;;) {
		n = n * 10 + c - '0';
		c = *++a0;
		if (c == '.')
			goto out;
		if (c == ' ' || c == 0 || (unsigned int)(c - '0') >= 0xA)
			goto out;
	}
out:
	*a1 = n;
	return a0;
}

// cc: ee-gcc2.96 -O2 -G0
void *getElemInfPtr(Obj *o, int id)
{
    void *tbl;

    tbl = o->tbl;
    if (isEffectiveVer(o) == 0) return 0;
    return searchStmId(tbl, id);
}

// cc: ee-gcc2.96 -O2 -G0
int getPicRate(int a0) {
    switch (a0) {
    case 1:
        return 0x5DA8;
    case 2:
        return 0x5DC0;
    case 3:
        return 0x61A8;
    case 4:
        return 0x7512;
    case 5:
        return 0x7530;
    case 6:
        return 0xC350;
    case 7:
        return 0xEA24;
    case 8:
        return 0xEA60;
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
int isEnableAudFtr(int id, Elem *e)
{
    int nz;
    int lt;

    if (chkStmId(id) != 0xC0) return 0;
    nz = (e->codec != 0);
    lt = (e->codec < 2);
    return lt && nz;
}

// cc: ee-gcc2.96 -O2 -G0
int isEnableVidFtr(int id, Elem *e)
{
    int nz;
    int lt;

    if (chkStmId(id) != 0xE0) return 0;
    nz = (e->codec != 0);
    lt = (e->codec < 2);
    return lt && nz;
}

// cc: ee-gcc2.96 -O2 -G0
int chkStmId(unsigned int id)
{
    if (id - 0xC0 < 0x20) return 0xC0;
    if (id - 0xE0 < 0x10) return 0xE0;
    if (id == 0xBD) goto bd;
    if (id != 0xBF) return 0;
bd:
    return 0xBD;
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void sceVu0RotMatrix(void *dst, void *src, float *ang) {
    func_0030A650(dst, src, ang[2]);
    sceVu0RotMatrixY(dst, dst, ang[1]);
    func_0030A700(dst, dst, ang[0]);
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void sceVu0CameraMatrix(void *dst, void *a1, void *a2, void *a3) {
    char M[0x40];
    char Tv[0x10];
    sceVu0UnitMatrix(M);
    sceVu0OuterProduct(Tv, a3, a2);
    sceVu0Normalize(M + 0x00, Tv);
    sceVu0Normalize(M + 0x20, a2);
    sceVu0OuterProduct(M + 0x10, M + 0x20, M + 0x00);
    sceVu0TransMatrix(M, M, a1);
    sceVu0InversMatrix(dst, M);
}

// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
void sceVu0NormalLightMatrix(void *dst, void *v1, void *v2, void *v3) {
    float tmp[4];
    float *m = (float *)dst;
    sceVu0ScaleVector(tmp, v1, -1.0f);
    sceVu0Normalize(dst, tmp);
    sceVu0ScaleVector(tmp, v2, -1.0f);
    sceVu0Normalize((char *)dst + 0x10, tmp);
    sceVu0ScaleVector(tmp, v3, -1.0f);
    sceVu0Normalize((char *)dst + 0x20, tmp);
    {
        float z = 0.0f, o = 1.0f;
        m[0xF] = o; m[0xE] = z; m[0xD] = z; m[0xC] = z;
    }
    sceVu0TransposeMatrix(dst, dst);
}
