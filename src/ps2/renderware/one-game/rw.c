/* rw: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2
typedef void *(*RwFreeListCallback)(void *, void *);

extern void j_RpGeometryDestroy(void *, void *);
extern void *RwFreeListForAllUsed(void *list, RwFreeListCallback callback,
                                  void *data);
extern void *RwFreeListDestroy(void *list);

void *_rpGeometryClose(void *arg0) {
  u8 *globals = ourGlobals;

  RwFreeListForAllUsed(*(void **)(globals + D_00393F98),
                       (RwFreeListCallback)j_RpGeometryDestroy, 0);
  RwFreeListDestroy(*(void **)(globals + D_00393F98));
  D_00393F9C--;
  *(void **)(globals + D_00393F98) = 0;

  return arg0;
}

// cc: ee-gcc2.9-991111-01 -O2
s32 _rpMeshDestroy(s32);                              /* extern */

typedef struct meh {
    s8 pad0[0x8];
    u16 unk8;
    s8 padA [0x32]; 
    s32 unk3C;
} meh;

void* RpGeometryLock(meh* arg0, s32 arg1) {
    s32 temp_a0;

    arg0->unk8 = (u16) (arg0->unk8 | arg1);
    if (arg1 & 1) {
        temp_a0 = arg0->unk3C;
        if (temp_a0 != 0) {
            _rpMeshDestroy(temp_a0);
            arg0->unk3C = 0;
        }
    }
    return arg0;
}

// cc: ee-gcc2.95.3-136 -O2 -G8
extern s32 (*dword_37344C[])(s32, void *, s32, s32);

s32 RwEngineGetCurrentSubSystem(void)
{
    s32 pad[4];
    s32 buf;
    s32 (*fn)(s32, void *, s32, s32);
    s32 v0;
    do {
        fn = dword_37344C[0];
        v0 = fn(0xF, &buf, 0, 0);
        if (v0 == 0) {
            buf = 0;
        }
    } while (0);
    (void)pad;
    return buf;
}

// cc: mwcps2-2.4-001213 -O3
typedef signed int s32;

#define RW_LIB_VERSION 0x37002

s32 RwEngineGetVersion(void) {
    return RW_LIB_VERSION;
}

// cc: ee-gcc2.9-991111-01 -O2 -G8
extern f32 flt_373454[];

f32 RwIm2DGetFarScreenZ(void) {
    return flt_373454[0];
}

// cc: ee-gcc2.9-991111a -O3 -ffast-math
f32 RwV3dLength(struct RwV3d * arg0) {
    /*
    f32 temp_f2;
    f32 temp_f0;
    f32 temp_f1;
    
    temp_f0 = ((f32 *)arg0)[0];
    temp_f2 = ((f32 *)arg0)[1];
    temp_f1 = ((f32 *)arg0)[2];
    return sqrtf((temp_f0 * temp_f0) + (temp_f2 * temp_f2) + (temp_f1 * temp_f1));
    */
    return sqrtf((arg0->x * arg0->x) + (arg0->y * arg0->y) + (arg0->z * arg0->z));
}
