/* lsc: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
int LSC_EntryFileRange(LscObj *lsc, const char *fname, void *dir, int ofst, int nsct)
{
    LscStm *stm;
    int last;
    unsigned int len;
    unsigned int i;
    int prev;
    int id;

    if (lsc == 0) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
        return -1;
    }
    if (lsc->nstm >= LSC_MAX_STM) {
        return -1;
    }
    if (fname == 0) {
        LSC_CallErrFunc("E0011: Illigal parameter fname=%s\n", fname);
        return -1;
    }
    last = (lsc->wpos + LSC_MAX_STM - 1) % LSC_MAX_STM;
    stm = &lsc->stms[lsc->wpos];
    stm->fname = fname;
    prev = lsc->stms[last].id;
    id = 0;
    if (prev != 0x7FFFFFFF) {
        id = prev + 1;
    }
    stm->id = id;
    len = strlen(fname);
    stm->fname_sum = 0;
    for (i = 0; i < len; i++) {
        stm->fname_sum += (unsigned char)fname[i];
    }
    stm->ofst = ofst;
    stm->nsct = nsct;
    stm->rdsct = 0;
    stm->stat = LSC_STM_STAT_WAIT;
    stm->dir = dir;
    lsc->wpos = (lsc->wpos + 1) % LSC_MAX_STM;
    lsc->nstm++;
    if (lsc->stat == LSC_STAT_WAIT) {
        lsc->stat = LSC_STAT_EXEC;
    }
    return id;
}

// cc: ee-gcc2.96 -O2 -G0
void LSC_ResetEntry(struct LSC *p)
{
    if (p == 0) {
        func_00335D40(D_00454C78);
        return;
    }
    if (p->f1 != 0) return;
    p->f1C = 0;
    p->f20 = 0;
    p->f24 = 0;
}

// cc: ee-gcc2.96 -O2 -G0
void LSC_Pause(LscObj *lsc, int sw)
{
    if (lsc == 0) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
        return;
    }
    if (sw == 1) {
        lsc->pause = sw;
    } else {
        lsc->pause = 0;
    }
}

// cc: ee-gcc2.96 -O2 -G0
int LSC_GetNumStm(LscObj *lsc)
{
    if (lsc == 0) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
        return -1;
    }
    return lsc->nstm;
}

// cc: ee-gcc2.96 -O2 -G0
int LSC_GetStmId(LscObj *lsc, int no)
{
    int slot;

    if (lsc == 0) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
        return -1;
    }
    if (no < 0 || no >= lsc->nstm) {
        LSC_CallErrFunc("E0009: Illigal parameter no=%d\n", no);
        return -1;
    }
    slot = (lsc->rpos + no) % LSC_MAX_STM;
    return lsc->stms[slot].id;
}

// cc: ee-gcc2.96 -O2 -G0
const char *LSC_GetStmFname(LscObj *lsc, int id)
{
    int i;

    if (lsc == 0) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
        return 0;
    }
    for (i = 0; i < LSC_MAX_STM; i++) {
        if (lsc->stms[i].id == id) {
            break;
        }
    }
    if (i == LSC_MAX_STM) {
        LSC_CallErrFunc("E0012: Can not find stream ID =%d\n", id);
        return 0;
    }
    return lsc->stms[i].fname;
}

// cc: ee-gcc2.96 -O2 -G0
int LSC_GetStmStat(LscObj *lsc, int id)
{
    int i;

    if (lsc == 0) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
        return -1;
    }
    for (i = 0; i < LSC_MAX_STM; i++) {
        if (lsc->stms[i].id == id) {
            break;
        }
    }
    if (i == LSC_MAX_STM) {
        LSC_CallErrFunc("E0012: Can not find stream ID =%d\n", id);
        return -1;
    }
    return lsc->stms[i].stat;
}

// cc: ee-gcc2.96 -O2 -G0
int LSC_GetStmRdSct(LscObj *lsc, int id)
{
    int i;

    if (lsc == 0) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
        return 0;
    }
    for (i = 0; i < LSC_MAX_STM; i++) {
        if (lsc->stms[i].id == id) {
            break;
        }
    }
    if (i == LSC_MAX_STM) {
        LSC_CallErrFunc("E0012: Can not find stream ID =%d\n", id);
        return 0;
    }
    return lsc->stms[i].rdsct;
}

// cc: ee-gcc2.96 -O2 -G0
void LSC_SetFlowLimit(LSC lsc, Sint32 min) {
    if (lsc == 0) {
        func_00335D40(D_00454F10);
        return;
    }
    if ((min < 0) || (min > lsc->bsize)) {
        func_00335D40(D_00454F40, min);
        return;
    }
    lsc->bufmin = min;
}

// cc: ee-gcc2.96 -O2 -G0
int LSC_GetFlowLimit(LscObj *lsc)
{
    if (lsc == 0) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
        return -1;
    }
    return lsc->flow_min;
}

// cc: ee-gcc2.96 -O2 -G0
void LSC_EntryChgStatFunc(LscStatFunc func, void *obj, void *usr)
{
    if (func == 0) {
        lsc_stat_func = 0;
        lsc_stat_obj = 0;
        lsc_stat_usr = 0;
        return;
    }
    lsc_stat_func = func;
    lsc_stat_obj = obj;
    lsc_stat_usr = usr;
}

// cc: ee-gcc2.96 -O2 -G0
void lsc_StatWait(FsCacheCtl *self)
{
    FsCacheEnt *e = &self->ent[self->cur];
    char *name;
    unsigned int len;
    unsigned int i;
    int sum;

    if (self->num > 0) {
        ADXSTM_StopNw(self->handle);
        ADXSTM_ReleaseFileNw(self->handle);
        name = e->name;
        len = strlen(name);
        sum = 0;
        for (i = 0; i < len; i++) {
            sum += (unsigned char)name[i];
        }
        if (sum != e->sum) {
            func_00335D40(D_00455000, e->name, len, sum);
            return;
        }
        ADXSTM_BindFileNw(self->handle, e->name, e->unk0C, e->unk10, e->unk14);
        ADXSTM_SetEos(self->handle, e->unk14);
        self->unk2C = e->unk14;
        e->unk1C = 0;
        self->active = 0;
        func_00328C80(self->handle, self->unk14, self->unk18);
        func_003280D8(self->handle, 0);
        func_003281C8(self->handle);
        self->active = 1;
        e->loaded = 1;
    }
}

// cc: ee-gcc2.96 -O2 -G0
void lsc_StatEnd(StmReqRing *r)
{
    int a = 0, c = 0, d = 0, b = 0;

    if (r->active == 0)
        return;
    if (r->mode == 1) {
        StmReq *q = &r->req[r->idx];
        c = q->c;
        a = q->a;
        b = q->b;
        d = q->d;
    }
    r->idx = (r->idx + 1) % 16;
    if (--r->count <= 0) {
        func_00335C30();
        r->done = 1;
    }
    if (r->mode == 1)
        func_00335638(r, a, b, c, d);
}
