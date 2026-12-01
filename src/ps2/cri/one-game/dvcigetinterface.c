/* dvcigetinterface: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G0
static DVCI dvci_alloc(void);
void dvci_call_errfn(DVCI dvci, const char *msg);
void dvci_conv_fname(const Sint8 *spath, Sint8 *tpath);
static void dvci_free(DVCI dvci);
void dvci_to_large_to_yen(Sint8 *fname);
void dvci_wait(void);
void dvCiClose(void *obj);
void dvCiEntryErrFunc(CVF_FS_ERRFN errfn, void *obj);
void dvCiExecHndl(DVCI dvci);
void dvCiExecServer(void);
Sint32 dvCiGetFileSize(const Sint8 *fname);
Sint32 dvCiGetNumTr(void *obj);
Sint32 dvCiGetSctLen(void *obj);
CVE_FS_ST dvCiGetStat(void *obj);
void* dvCiOpen(Sint8 *fname, void *prm, CVE_FS_OP rw);
Sint32 dvCiReqRd(void *obj, Sint32 nsct, void *buf);
Sint32 dvCiSeek(void *obj, Sint32 nsct, CVE_FS_SK mode);
void dvCiStopTr(void *obj);
Sint32 dvCiTell(void *obj);
CVS_FS_IF dvg_ci_vtbl = { dvCiExecServer, dvCiEntryErrFunc, dvCiGetFileSize, NULL, dvCiOpen, dvCiClose, dvCiSeek, dvCiTell, dvCiReqRd, NULL, dvCiStopTr, dvCiGetStat, dvCiGetSctLen, NULL, dvCiGetNumTr, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };

// 100% matching!
CVFS_IF dvCiGetInterface()
{
    return &dvg_ci_vtbl;
}
