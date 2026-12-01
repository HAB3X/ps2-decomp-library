/* sfxa: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.96 -O2 -g2
#define MAX_SFXA_HANDLES 0x8

typedef struct {
    Uint32 isUsed;
    Uint32 bNeedUpdateLumiTbl;
    Uint32 isTransparencyKeyWhite;
    Sint32 transparencyInThreshold;
    Sint32 transparencyOutThreshold;
} SFXA_OBJ;

typedef struct {
    Uint32 numHandlesAllocated;
    Uint32 numHandles;
    SFXA_OBJ handles[MAX_SFXA_HANDLES];
} SFXA_LIBWORK;

typedef SFXA_OBJ *SFXA;

void sfxalp_InitHn(SFXA);
SFXA sfxalp_SearchFreeHn();
extern SFXA_LIBWORK sfxa_work;

SFXA SFXA_Create(void) {
    SFXA sfxa = sfxalp_SearchFreeHn();
    if (sfxa != NULL) {
        sfxalp_InitHn(sfxa);
        sfxa_work.numHandlesAllocated++;
        sfxa->isUsed = TRUE;
        return sfxa;
    }
    return NULL;
}

// cc: ee-gcc2.96 -O2
void SFXA_Destroy(SFXA sfxa) {
    if (sfxa) {
        sfxa->used = FALSE;
        sfxa_work.num_handles_allocated--;
    }
}

// cc: ee-gcc2.96 -O2
void SFXA_Finish(void) {}

// cc: ee-gcc2.96 -O2 -g2
void SFXA_GetLumiPrm(SFXA sfxa, Sint32* thresholdIn, Sint32* thresholdOut, Sint32* key) {
    AlphaKey* pKey = &sfxa->key;
    *key = sfxa->key.lumiKey;
    *thresholdIn = pKey->thresholdIn;
    *thresholdOut = pKey->thresholdOut;
}

// cc: ee-gcc2.96 -O2
void SFXA_Init(void) {
    sfxalp_InitLibWork();
}

// cc: ee-gcc2.96 -O2 -g2
Bool SFXA_IsNeedUpdateLumiTbl(SFXA sfxa) {
    return sfxa->bNeedUpdateLumiTbl;
}

// cc: ee-gcc2.96 -O2
void SFXA_MakeAlp3Tbl(SFXA sfxa, Uint32 num_frames, void* color_adj_tbl) {
    CFT_MakeArgb8888Alp3Tbl(color_adj_tbl);
}

// cc: ee-gcc2.96 -O2 -g2
void SFXA_MakeAlpLumiTbl(SFXA sfxa, Sint32 num_frames, void* color_adj_tbl) {
    AlphaKey* key = &sfxa->key;
    CFT_MakeArgb8888AlpLumiTbl(key->lumi_key, key->threshold_in, key->threshold_out, color_adj_tbl);
    sfxa->need_update_lumi_tbl = FALSE;
}
