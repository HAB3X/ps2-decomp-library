/* svm: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void svm_lock(int a0) {
    void (*fn)(int);
    fn = D_007588A0.fn;
    if (fn) {
        fn(D_007588A0.arg);
        if (D_003E9948 == 0) {
            D_003E994C = a0;
        }
        D_003E9948++;
    }
}

// cc: ee-gcc2.96 -O2 -G0
void svm_unlock(int owner)
{
    void (*fn)(int);

    fn = D_007588A8.fn;
    if (fn) {
        D_003E9948--;
        if (D_003E9948 == 0) {
            if (D_003E994C != owner)
                PrintfErrorReport(D_00455E78, D_003E994C, owner);
            D_003E994C = 0;
        }
        D_007588A8.fn(D_007588A8.arg);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void SVM_CallErr1(const char *msg)
{
    strncpy(svm_errmsg, msg, sizeof(svm_errmsg) - 1);
    if (svm_cberr.func != 0) {
        svm_cberr.func(svm_cberr.obj, svm_errmsg);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void SVM_CallErr2(const char *msg1, const char *msg2)
{
    strncpy(svm_errmsg, msg1, sizeof(svm_errmsg) - 1);
    strncat(svm_errmsg, msg2, sizeof(svm_errmsg) - 1);
    if (svm_cberr.func != 0) {
        svm_cberr.func(svm_cberr.obj, svm_errmsg);
    }
}

// cc: ee-gcc2.96 -O2 -G0
void SVM_ItoA(long value, char *buf, long size)
{
    long i;
    long len;

    for (i = 0; i < SVM_ITOA_DIGITS; i++) {
        buf[i] = value % 10;
        value /= 10;
        if (value == 0) {
            buf[i] = 0;
            break;
        }
    }
    len = strlen(svm_itoa_work);
    if (len >= size - 1) {
        len = size - 1;
    }
    for (i = 0; i < len; i++) {
        buf[i] = svm_itoa_work[len - 1 - i];
    }
    buf[i] = 0;
}

// cc: ee-gcc2.96 -O2 -G0
void SVM_ItoA2(long value1, long value2, char *buf, long size)
{
    char *end;

    SVM_ItoA(value1, buf, size);
    strncat(buf, svm_itoa_separator, (int)size - strlen(buf) - 1);
    end = buf + strlen(buf);
    SVM_ItoA(value2, end, 4 - strlen(buf));
}

// cc: ee-gcc2.96 -O2 -G0
int SVM_SetCbSvr(int svtype, SvmSvrFunc func, void *obj)
{
    int id;

    SVM_Lock();
    for (id = 0; id < SVM_SVR_NUM; id++) {
        SvmSvr *svr = &svm_svr[svtype][id];

        if (svr->func == 0) {
            svr->func = func;
            svr->obj = obj;
            break;
        }
    }
    if (id == SVM_SVR_NUM) {
        SVM_CallErr1(SVM_SetCbSvr_too_many_server_function);
    }
    SVM_Unlock();
    return id == SVM_SVR_NUM ? -1 : id;
}

// cc: ee-gcc2.96 -O2 -G0
void SVM_DelCbSvr(int svtype, unsigned int id)
{
    if (id >= SVM_SVR_NUM) {
        SVM_CallErr1(SVM_DelCbSvr_illegal_id);
    }
    SVM_Lock();
    svm_svr[svtype][id].func = 0;
    svm_svr[svtype][id].obj = 0;
    SVM_Unlock();
}

// cc: ee-gcc2.96 -O2 -G0
void SVM_SetCbSvrId(int svtype, unsigned int id, SvmSvrFunc func, void *obj)
{
    SvmSvr *svr;

    if (id >= SVM_SVR_NUM) {
        SVM_CallErr1(SVM_SetCbSvrId_illegal_id);
    }
    /* the svtype check tests id */
    if (svtype < 0 || (int)id >= SVM_SVTYPE_NUM) {
        SVM_CallErr1(SVM_SetCbSvrId_illegal_svtype);
    }
    SVM_Lock();
    svr = &svm_svr[svtype][id];
    if (svr->func != 0) {
        SVM_CallErr1(SVM_SetCbSvrId_over_write_callback_function);
    }
    svr->func = func;
    svr->obj = obj;
    SVM_Unlock();
}

// cc: ee-gcc2.96 -O2 -G0
void SVM_SetCbBdr(int i, void (*fn)(int), int arg)
{
    Forward33B568_33B658();
    D_00758860[i].fn = fn;
    D_00758860[i].arg = arg;
    Forward33B5C8_33B670();
}

// cc: ee-gcc2.96 -O2 -G0
void SVM_GotoSvrBorder(int i)
{
    void (*fn)(int);
    fn = D_00758860[i].fn;
    if (fn != 0) fn(D_00758860[i].arg);
}

// cc: ee-gcc2.96 -O2 -G0
void SVM_SetCbErr(SvmErrFunc func, void *obj)
{
    SVM_Lock();
    svm_cberr.func = func;
    svm_cberr.obj = obj;
    SVM_Unlock();
}

// cc: ee-gcc2.96 -O2 -G0
int SVM_ExecSvrFunc(int svtype)
{
    SvmSvr *svr;
    int busy;
    int id;

    busy = 0;
    svr = svm_svr[svtype];
    for (id = 0; id < SVM_SVR_NUM; id++, svr++) {
        if (svr->func != 0) {
            svm_svr_busy[svtype] = 1;
            busy |= svr->func(svr->obj);
            svm_svr_busy[svtype] = 0;
        }
    }
    svm_exec_cnt[svtype]++;
    return busy;
}

// cc: ee-gcc2.96 -O2 -G0
int SVM_GetExecCount(int svtype)
{
    int ok = (unsigned int)svtype < 7;
    int *p = &svm_exec_cnt[svtype];
    if (ok) {
        return *p;
    }
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
void SVM_Init(void)
{
    if (svm_init_cnt == 0) {
        svm_reset_variable();
    }
    svm_init_cnt++;
}

// cc: ee-gcc2.96 -O2 -G0
void SVM_Finish(void)
{
    svm_init_cnt--;
    if (svm_init_cnt == 0) {
        svm_reset_variable();
        memset(&svm_cberr, 0, sizeof(svm_cberr));
    }
}

// cc: ee-gcc2.96 -O2 -G0
int SVM_TestAndSet(int *a0) {
    int r;
    int t;
    if (D_007588B8 != 0) {
        r = D_007588B8();
    } else {
        Forward33B568_33B658();
        t = *a0;
        *a0 = 1;
        r = ((t ^ 1) != 0);
        Forward33B5C8_33B670();
    }
    return r;
}
