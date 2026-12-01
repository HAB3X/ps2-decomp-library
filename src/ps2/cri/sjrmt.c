/* sjrmt: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void SJRMT_Destroy(int a0) {
    D_00758400 = a0;
    DTX_CallUrpc(0x23, &D_00758400, 1, 0, 0);
}

// cc: ee-gcc2.96 -O2 -G0
int *SJRMT_GetUuid(void *sjrmt)
{
    sjrmt_sbuf[0] = (int)sjrmt;
    DTX_CallUrpc(SJRMT_RPC_GET_UUID, sjrmt_sbuf, 1, sjrmt_rbuf, 4);
    sjrmt_uuid[0] = sjrmt_rbuf[0];
    sjrmt_uuid[1] = sjrmt_rbuf[1];
    sjrmt_uuid[2] = sjrmt_rbuf[2];
    sjrmt_uuid[3] = sjrmt_rbuf[3];
    return sjrmt_uuid;
}

// cc: ee-gcc2.96 -O2 -G0
void SJRMT_Reset(void *sjrmt)
{
    sjrmt_sbuf[0] = (int)sjrmt;
    DTX_CallUrpc(SJRMT_RPC_RESET, sjrmt_sbuf, 1, 0, 0);
}

// cc: ee-gcc2.96 -O2 -G0
void SJRMT_GetChunk(void *sjrmt, int line, int nbyte, SfdSjChunk *ck)
{
    sjrmt_sbuf[0] = (int)sjrmt;
    sjrmt_sbuf[1] = line;
    sjrmt_sbuf[2] = nbyte;
    DTX_CallUrpc(SJRMT_RPC_GET_CHUNK, sjrmt_sbuf, 3, sjrmt_rbuf, 2);
    ck->data = (char *)sjrmt_rbuf[0];
    ck->len = sjrmt_rbuf[1];
}

// cc: ee-gcc2.96 -O2 -G0
void SJRMT_UngetChunk(void *sjrmt, int line, SfdSjChunk *ck)
{
    char *data = ck->data;

    sjrmt_sbuf[0] = (int)sjrmt;
    sjrmt_sbuf[1] = line;
    sjrmt_sbuf[2] = (int)data;
    sjrmt_sbuf[3] = ck->len;
    DTX_CallUrpc(SJRMT_RPC_UNGET_CHUNK, sjrmt_sbuf, 4, 0, 0);
}

// cc: ee-gcc2.96 -O2 -G0
int SJRMT_PutChunk(void *sjrmt, int line, SfdSjChunk *ck)
{
    char *data = ck->data;

    sjrmt_sbuf[0] = (int)sjrmt;
    sjrmt_sbuf[1] = line;
    sjrmt_sbuf[2] = (int)data;
    sjrmt_sbuf[3] = ck->len;
    return DTX_CallUrpc(SJRMT_RPC_PUT_CHUNK, sjrmt_sbuf, 4, 0, 0);
}

// cc: ee-gcc2.96 -O2 -G0
int SJRMT_GetNumData(int a, int b)
{
    D_00758400[0] = a;
    D_00758400[1] = b;
    DTX_CallUrpc(0x29, D_00758400, 2, D_00758500, 1);
    return D_00758500[0];
}

// cc: ee-gcc2.96 -O2 -G0
int SJRMT_IsGetChunk(void *sjrmt, int line, int nbyte, int *rbyte)
{
    sjrmt_sbuf[0] = (int)sjrmt;
    sjrmt_sbuf[1] = line;
    sjrmt_sbuf[2] = nbyte;
    DTX_CallUrpc(SJRMT_RPC_IS_GET_CHUNK, sjrmt_sbuf, 3, sjrmt_rbuf, 1);
    *rbyte = sjrmt_rbuf[1];
    return sjrmt_rbuf[0];
}

// cc: ee-gcc2.96 -O2 -G0
void SJRMT_Init(void)
{
    int unused = D_003E8DC8;
    if (D_003E8DCC == 0) DTX_Init();
    D_003E8DCC = D_003E8DCC + 1;
}
