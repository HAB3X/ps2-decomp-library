/* libgte: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: PsyQ 4.0
static void ApplyLongVector(const VECTOR *in, VECTOR *out) {
    const s32 *from = &in->vx;
    s32 *to = &out->vx;
    s32 low[3];
    s32 high[3];
    s32 upper[3];
    s32 i;

    for (i = 0; i < 3; i++) {
        s32 value = from[i];

        if (value < 0) {
            high[i] = -((s32)(0U - (u32)value) >> 15);
            low[i] = -((s32)(0U - (u32)value) & 0x7FFF);
        } else {
            high[i] = value >> 15;
            low[i] = value & 0x7FFF;
        }
    }
    port_GteLoadData(PORT_GTE_IR1, high, 3);
    port_GteCommand(PORT_GTE_CMD_RTIR_SF0);
    port_GteStoreData(PORT_GTE_MAC1, upper, 3);
    port_GteLoadData(PORT_GTE_IR1, low, 3);
    port_GteCommand(PORT_GTE_CMD_RTIR);
    for (i = 0; i < 3; i++) {
        to[i] =
            (s32)(port_GteReadData(PORT_GTE_MAC1 + i) + ((u32)upper[i] << 3));
    }
}

// cc: maspsx
GteVector *ApplyMatrix(const GteMatrix *matrix, const GteShortVector *v,
                       GteVector *out) {
    const GteMatrixWords *m = (const GteMatrixWords *)matrix;
    register int r0 asm("$8") = m->r11_r12;
    register int r1 asm("$9") = m->r13_r21;
    register int r2 asm("$10") = m->r22_r23;
    register int r3 asm("$11") = m->r31_r32;
    register int r4 asm("$12") = m->r33_pad;
    GteVector *ret;
    gte_ctc2_0(r0);
    gte_ctc2_1(r1);
    gte_ctc2_2(r2);
    gte_ctc2_3(r3);
    gte_ctc2_4(r4);
    gte_lwc2_0_0(v);
    gte_lwc2_1_4(v);
    gte_cop2_hazard_slot();
    gte_mvmva_rotation_v0_sf12();
    gte_swc2_25_0(out);
    gte_swc2_26_4(out);
    gte_swc2_27_8(out);
    asm volatile("" : "=r"(ret) : "0"(out));
    return ret;
}

// cc: maspsx
GteShortVector *ApplyMatrixSV(const GteMatrix *matrix, const GteShortVector *v,
                       GteShortVector *out) {
    const GteMatrixWords *m = (const GteMatrixWords *)matrix;
    register int r0 asm("$8") = m->r11_r12;
    register int r1 asm("$9") = m->r13_r21;
    register int r2 asm("$10") = m->r22_r23;
    register int r3 asm("$11") = m->r31_r32;
    register int r4 asm("$12") = m->r33_pad;
    GteShortVector *ret;
    gte_ctc2_0(r0);
    gte_ctc2_1(r1);
    gte_ctc2_2(r2);
    gte_ctc2_3(r3);
    gte_ctc2_4(r4);
    gte_lwc2_0_0(v);
    gte_lwc2_1_4(v);
    gte_cop2_hazard_slot();
    gte_mvmva_rotation_v0_sf12();
    /* Matrix words are loaded; reuse their scratch registers for the result. */
    gte_mfc2_9(r0);
    gte_mfc2_10(r1);
    gte_mfc2_11(r2);
    out->x = r0;
    out->y = r1;
    out->z = r2;
    asm volatile("" ::: "memory");
    asm volatile("" : "=r"(ret) : "0"(out));
    return ret;
}

// cc: MASPSX
Vec3i *ApplyRotMatrix(const Vec3s8 *input, Vec3i *output) {
    Vec3i *r;
    RR_GTE_LDV0_2W(input);
    RR_GTE_MVMVA_ROT_V0_1NOP();
    RR_GTE_SWC2_TRIPLE_AT(9, 0, 10, 4, 11, 8, output);
    /* ASM_BARRIER: legacy, reason not recorded (forces reg copy/CSE/scheduling); retire & retest with fd.py */
    __asm__ volatile ("" : "=r"(r) : "0"(output));
    return r;
}

// cc: PsyQ 4.0
VECTOR *ApplyRotMatrixLV(VECTOR *v0, VECTOR *v1) {
    ApplyLongVector(v0, v1);
    return v1;
}

// cc: PsyQ 4.0
static void Average(const s32 *first, const s32 *second, s32 count, s32 p0,
                    s32 p1, u32 scale, u32 add) {
    port_GteWriteData(PORT_GTE_IR0, (u32)p0);
    port_GteLoadData(PORT_GTE_IR1, first, count);
    port_GteCommand(scale);
    port_GteWriteData(PORT_GTE_IR0, (u32)p1);
    port_GteLoadData(PORT_GTE_IR1, second, count);
    port_GteCommand(add);
}

// cc: PsyQ 4.0
static void AverageBytes(
    const u8 *v0, const u8 *v1, s32 p0, s32 p1, u8 *v2, s32 count) {
    s32 first[3];
    s32 second[3];
    s32 i;

    for (i = 0; i < count; i++) {
        first[i] = v0[i];
        second[i] = v1[i];
    }
    Average(first, second, count, p0, p1, PORT_GTE_CMD_GPF0, PORT_GTE_CMD_GPL0);
    for (i = 0; i < count; i++) {
        v2[i] = (u8)((s32)port_GteReadData(PORT_GTE_MAC1 + i) >> 12);
    }
}

// cc: PsyQ 4.0
static void AverageShort(
    SVECTOR *v0, SVECTOR *v1, s32 p0, s32 p1, SVECTOR *v2, u32 scale, u32 add) {
    s32 first[3];
    s32 second[3];

    first[0] = v0->vx;
    first[1] = v0->vy;
    first[2] = v0->vz;
    second[0] = v1->vx;
    second[1] = v1->vy;
    second[2] = v1->vz;
    Average(first, second, 3, p0, p1, scale, add);
    v2->vx = (s16)port_GteReadData(PORT_GTE_IR1);
    v2->vy = (s16)port_GteReadData(PORT_GTE_IR2);
    ((u32 *)v2)[1] = port_GteReadData(PORT_GTE_IR3);
}

// cc: gcc-2.7.2-psx
long AverageZ3(long sz0, long sz1, long sz2) {
    long otz;

    gte_ldsz3(sz0, sz1, sz2);
    gte_avsz3_b();
    gte_read_otz(otz);
    return otz;
}

// cc: gcc-2.7.2-psx
long AverageZ4(long sz0, long sz1, long sz2, long sz3) {
    long otz;

    gte_ldsz4(sz0, sz1, sz2, sz3);
    gte_avsz4_b();
    gte_read_otz(otz);
    return otz;
}

// cc: MASPSX
void ColorCol(int *a0, int *a1, int *a2) {
    RR_GTE_LWC2_IR(a0);
    RR_GTE_LWC2_AT(6, 0, a1);
    RR_GTE_CMD_1NOP(0x4B38041C);
    RR_GTE_SWC2_AT(22, 0, a2);
}

// cc: MASPSX
void ColorDpq(int *a0, int *a1, int a2, int *a3) {
    RR_GTE_LWC2_IR(a0);
    RR_GTE_LWC2_AT(6, 0, a1);
    RR_GTE_MTC2(a2, 8);
    RR_GTE_CMD_1NOP(0x4B280414);
    RR_GTE_SWC2_AT(22, 0, a3);
}

// cc: unknown
s32 CordicRotate(s32 value) {
    s32 data[16];
    s32 *hi;
    register s32 *lo asm("$6");
    s32 i;
    s32 offset;
    s32 temp;
    s32 nextLo;
    s32 nextHi;
    s32 loValue;
    s32 shifted;
    s32 oldShift;
    s32 magic;

    magic = 0x5D50AD;
    i = 1;
    hi = &data[9];
    lo = &data[1];
    lo[0] = value + magic;
    hi[0] = value - magic;

    do {
        if (i != 4) {
            temp = lo[8];
            offset = i << 2;
            if (temp >= 0) {
                shifted = temp >> i;
                loValue = lo[0];
                lo[1] = loValue - shifted;
                *(s32 *)((u8 *)hi + offset) = lo[8] - (lo[0] >> i);
            } else {
                lo[1] = (temp >> i) + lo[0];
                *(s32 *)((u8 *)hi + offset) = (lo[0] >> i) + lo[8];
            }
        } else {
            temp = data[12];
            if (temp >= 0) {
                nextLo = data[4] - (temp >> 4);
                oldShift = data[4] >> 4;
                nextHi = temp - oldShift;
                data[4] = nextLo;
                data[12] = nextHi;
                if (nextHi >= 0) {
                    data[5] = nextLo - (nextHi >> 4);
                    data[13] = nextHi - (nextLo >> 4);
                } else {
                    data[5] = (nextHi >> 4) + nextLo;
                    data[13] = (nextLo >> 4) + nextHi;
                }
            } else {
                nextLo = (temp >> 4) + data[4];
                oldShift = data[4] >> 4;
                nextHi = oldShift + temp;
                data[4] = nextLo;
                data[12] = nextHi;
                if (nextHi >= 0) {
                    data[5] = nextLo - (nextHi >> 4);
                    data[13] = nextHi - (nextLo >> 4);
                } else {
                    data[5] = (nextHi >> 4) + nextLo;
                    data[13] = (nextLo >> 4) + nextHi;
                }
            }
        }

        i++;
        lo++;
    } while (i < 7);

    return data[7];
}

// cc: unknown
void DpqColor(void *in, void *rgb, s32 ir0, void *out) {
    gte_ldir(in);
    gte_lwc2(6, rgb);
    gte_mtc2(ir0, 8);
    gte_nop();
    gte_dpcl();
    gte_swc2(22, out);
}

// cc: gcc-2.7.2-psx
void DpqColor3(CVECTOR* v0, CVECTOR* v1, CVECTOR* v2, long p, CVECTOR* volatile v3, CVECTOR* volatile v4,
               CVECTOR* volatile v5) {
    gte_ldrgb3(v0, v1, v2);
    gte_lddp(p);
    gte_dpct_b();
    {
        register CVECTOR* r0 asm("$8") = v3;
        register CVECTOR* r1 asm("$9") = v4;
        register CVECTOR* r2 asm("$10") = v5;

        gte_strgb3(r0, r1, r2);
    }
}

// cc: gcc-2.7.2-psx
void DpqColorLight(VECTOR* v0, CVECTOR* v1, long p, CVECTOR* v2) {
    gte_ldlvl(v0);
    gte_ldrgb_dp(v1, p);
    gte_dpcl_b();
    gte_strgb(v2);
}

// cc: MASPSX
int GteAvsz3(void) {
    int v;
    RR_GTE_OP(0x4B58002D);
    RR_GTE_MFC2(v, 7);
    return v;
}

// cc: MASPSX
int GteAvsz4(void) {
    int v;
    RR_GTE_OP(0x4B68002E);
    RR_GTE_MFC2(v, 7);
    return v;
}

// cc: gcc-2.7.2-psx
void Intpl(VECTOR* v0, long p, CVECTOR* v1) {
    gte_ldlvl(v0);
    gte_lddp(p);
    gte_intpl_b();
    gte_strgb(v1);
}

// cc: gcc-2.7.2-psx
void LightColor(VECTOR* v0, VECTOR* v1) {
    gte_ldlvl(v0);
    gte_lcir_b();
    gte_stlvl(v1);
}

// cc: maspsx
void LoadAverage0(void *first, void *second, int first_scale, int second_scale,
                  void * volatile output) {
    int lzcr;

    gte_ldir0(first_scale);
    gte_ldir123v(first);
    gte_gpf0();
    gte_getlzcr_now(lzcr);
    gte_ldir0(second_scale);
    gte_ldir123v(second);
    gte_gpl0();
    gte_stir123_gpl(output);
}

// cc: maspsx
void LoadAverage12(void *first, void *second, int first_scale, int second_scale,
                   void * volatile output) {
    int lzcr;

    gte_ldir0(first_scale);
    gte_ldir123v(first);
    gte_gpf12();
    gte_getlzcr_now(lzcr);
    gte_ldir0(second_scale);
    gte_ldir123v(second);
    gte_gpl12();
    gte_stir123_gpl(output);
}

// cc: maspsx
void LoadAverageByte(void *first, void *second, int first_scale,
                     int second_scale, void * volatile output) {
    int lzcr;
    register unsigned char *out asm("$13");
    register int gte_x asm("$8");
    register int gte_y asm("$9");
    register int gte_shift asm("$11");

    gte_load_byte2(first);
    gte_ldir0(first_scale);
    gte_mtc2_9(gte_x);
    gte_mtc2_10(gte_y);
    gte_gpf0();
    gte_load_byte2(second);
    gte_getlzcr_now(lzcr);
    gte_ldir0(second_scale);
    gte_mtc2_9(gte_x);
    gte_mtc2_10(gte_y);
    gte_set_shift12();
    gte_gpl0_now();
    out = output;
    gte_getmac12_staged(out);
    gte_x >>= gte_shift;
    gte_y >>= gte_shift;
    out[0] = gte_x;
    out[1] = gte_y;
    asm volatile("" : : : "memory");
}

// cc: maspsx
void LoadAverageCol(void *first, void *second, int first_scale,
                    int second_scale, void * volatile output) {
    int lzcr;
    register unsigned char *out asm("$13");
    register int gte_x asm("$8");
    register int gte_y asm("$9");
    register int gte_z asm("$10");
    register int gte_shift asm("$11");

    gte_load_byte3(first);
    gte_ldir0(first_scale);
    gte_mtc2_9(gte_x);
    gte_mtc2_10(gte_y);
    gte_mtc2_11(gte_z);
    gte_gpf0();
    gte_load_byte3(second);
    gte_getlzcr_now(lzcr);
    gte_ldir0(second_scale);
    gte_mtc2_9(gte_x);
    gte_mtc2_10(gte_y);
    gte_mtc2_11(gte_z);
    gte_set_shift12();
    gte_gpl0_now();
    out = output;
    gte_getmac123_staged(out);
    gte_x >>= gte_shift;
    gte_y >>= gte_shift;
    gte_z >>= gte_shift;
    out[0] = gte_x;
    out[1] = gte_y;
    out[2] = gte_z;
    asm volatile("" : : : "memory");
}

// cc: maspsx
void LoadAverageShort0(void *first, void *second, int first_scale,
                       int second_scale, void * volatile output) {
    int lzcr;
    register int *out asm("$13");
    register int gte_x asm("$8");
    register int gte_y asm("$9");
    register int gte_z asm("$10");

    gte_x = ((int *)first)[0];
    gte_z = ((volatile int *)first)[1];
    gte_y = gte_x >> 16;
    gte_x &= 0xFFFF;
    gte_z &= 0xFFFF;
    gte_ldir0(first_scale);
    gte_mtc2_9(gte_x);
    gte_mtc2_10(gte_y);
    gte_mtc2_11(gte_z);
    gte_gpf0();
    gte_x = ((int *)second)[0];
    gte_z = ((volatile int *)second)[1];
    gte_y = gte_x >> 16;
    gte_x &= 0xFFFF;
    gte_z &= 0xFFFF;
    gte_getlzcr_now(lzcr);
    gte_ldir0(second_scale);
    gte_mtc2_9(gte_x);
    gte_mtc2_10(gte_y);
    gte_mtc2_11(gte_z);
    gte_gpl0();
    gte_mfc2_9(gte_x);
    gte_mfc2_10(gte_y);
    gte_x &= 0xFFFF;
    gte_y = (unsigned int)gte_y << 16;
    gte_x |= gte_y;
    out = output;
    gte_mfc2_11(gte_z);
    ((volatile int *)out)[0] = gte_x;
    ((volatile int *)out)[1] = gte_z;
}

// cc: maspsx
void LoadAverageShort12(void *first, void *second, int first_scale,
                        int second_scale, void * volatile output) {
    int lzcr;
    register int *out asm("$13");
    register int gte_x asm("$8");
    register int gte_y asm("$9");
    register int gte_z asm("$10");

    gte_x = ((int *)first)[0];
    gte_z = ((volatile int *)first)[1];
    gte_y = gte_x >> 16;
    gte_x &= 0xFFFF;
    gte_z &= 0xFFFF;
    gte_ldir0(first_scale);
    gte_mtc2_9(gte_x);
    gte_mtc2_10(gte_y);
    gte_mtc2_11(gte_z);
    gte_gpf12();
    gte_x = ((int *)second)[0];
    gte_z = ((volatile int *)second)[1];
    gte_y = gte_x >> 16;
    gte_x &= 0xFFFF;
    gte_z &= 0xFFFF;
    gte_getlzcr_now(lzcr);
    gte_ldir0(second_scale);
    gte_mtc2_9(gte_x);
    gte_mtc2_10(gte_y);
    gte_mtc2_11(gte_z);
    gte_gpl12();
    gte_mfc2_9(gte_x);
    gte_mfc2_10(gte_y);
    gte_x &= 0xFFFF;
    gte_y = (unsigned int)gte_y << 16;
    gte_x |= gte_y;
    out = output;
    gte_mfc2_11(gte_z);
    ((volatile int *)out)[0] = gte_x;
    ((volatile int *)out)[1] = gte_z;
}

// cc: MASPSX
void LocalLight(int *a0, int *a1) {
    RR_GTE_LWC2_PAIR_AT(0, 0, 1, 4, a0);
    RR_GTE_CMD_1NOP(0x4A4A6412);
    RR_GTE_SWC2_TRIPLE_AT(9, 0, 10, 4, 11, 8, a1);
}

// cc: gcc-2.7.2-psx
long Lzc(long data) {
    long count;

    gte_ldlzc(data);
    __asm__ volatile("nop; nop");
    gte_read_lzcr(count);
    return count;
}

// cc: maspsx
GteMatrix *MulRotMatrix(GteMatrix *right) {
    register u32 xy asm("$8");
    register u32 packed asm("$9");
    register u32 z asm("$10");
    register u32 firstX asm("$11");
    register u32 firstY asm("$12");
    register u32 firstZ asm("$13");
    register u32 secondX asm("$14");
    register u32 secondY asm("$15");
    register u32 secondZ asm("$24");
    register u32 mask asm("$1");
    GteMatrix *ret;
    GteMatrix *out = right;
    const GteMatrixWords *b = (const GteMatrixWords *)right;
    GteMatrixWords *c = (GteMatrixWords *)out;
    /* Pack column zero as VXY0 and VZ0. All input columns precede output stores. */
    xy = b->r11_r12;
    packed = b->r13_r21;
    z = b->r31_r32;
    asm volatile("" : "=r"(xy), "=r"(packed), "=r"(z) : "0"(xy), "1"(packed), "2"(z));
    xy &= 0xffff;
    mask = 0xffff0000U;
    asm volatile("" : "=r"(mask) : "0"(mask));
    packed &= mask;
    xy |= packed;
    gte_mtc2_0(xy);
    gte_mtc2_1(z);
    gte_cop2_hazard_slot();
    gte_mvmva_rotation_v0_sf12();
    /* Start column one while retaining column zero in scalar registers. */
    xy = (u16)right->m[0][1];
    packed = b->r22_r23;
    z = right->m[2][1];
    packed <<= 16;
    xy |= packed;
    gte_mfc2_9(firstX);
    gte_mfc2_10(firstY);
    gte_mfc2_11(firstZ);
    gte_mtc2_0(xy);
    gte_mtc2_1(z);
    gte_cop2_hazard_slot();
    gte_mvmva_rotation_v0_sf12();
    /* Start column two while retaining column one. */
    xy = (u16)right->m[0][2];
    packed = b->r22_r23;
    z = b->r33_pad;
    asm volatile("" : "=r"(xy), "=r"(packed), "=r"(z) : "0"(xy), "1"(packed), "2"(z));
    mask = 0xffff0000U;
    packed &= mask;
    xy |= packed;
    gte_mfc2_9(secondX);
    gte_mfc2_10(secondY);
    gte_mfc2_11(secondZ);
    gte_mtc2_0(xy);
    gte_mtc2_1(z);
    gte_cop2_hazard_slot();
    gte_mvmva_rotation_v0_sf12();
    firstX &= 0xffff;
    secondX <<= 16;
    secondX |= firstX;
    c->r11_r12 = secondX;
    asm volatile("" : "=r"(firstZ), "=r"(secondZ) : "0"(firstZ), "1"(secondZ), "m"(c->r11_r12));
    firstZ &= 0xffff;
    secondZ <<= 16;
    secondZ |= firstZ;
    c->r31_r32 = secondZ;
    gte_mfc2_9(xy);
    gte_mfc2_10(packed);
    xy &= 0xffff;
    firstY <<= 16;
    xy |= firstY;
    c->r13_r21 = xy;
    asm volatile("" : "=r"(secondY), "=r"(packed) : "0"(secondY), "1"(packed), "m"(c->r13_r21));
    secondY &= 0xffff;
    packed <<= 16;
    packed |= secondY;
    c->r22_r23 = packed;
    gte_swc2_11_16(out);
    ret = out;
    asm volatile("" : "=r"(ret) : "0"(ret));
    return ret;
}

// cc: unknown
void *MulRotMatrix0(void *lhs, void *rhs) {
    asm volatile(
        "lhu $8,0($4)\n"
        "lw $9,4($4)\n"
        "lw $10,12($4)\n"
        "lui $1,0xFFFF\n"
        "and $9,$9,$1\n"
        "or $8,$8,$9\n"
        "mtc2 $8,$0\n"
        "mtc2 $10,$1\n"
        "nop\n"
        "cop2 0x486012\n"
        "lhu $8,2($4)\n"
        "lw $9,8($4)\n"
        "lh $10,14($4)\n"
        "sll $9,$9,16\n"
        "or $8,$8,$9\n"
        "mfc2 $11,$9\n"
        "mfc2 $12,$10\n"
        "mfc2 $13,$11\n"
        "mtc2 $8,$0\n"
        "mtc2 $10,$1\n"
        "nop\n"
        "cop2 0x486012\n"
        "lhu $8,4($4)\n"
        "lw $9,8($4)\n"
        "lw $10,16($4)\n"
        "lui $1,0xFFFF\n"
        "and $9,$9,$1\n"
        "or $8,$8,$9\n"
        "mfc2 $14,$9\n"
        "mfc2 $15,$10\n"
        "mfc2 $24,$11\n"
        "mtc2 $8,$0\n"
        "mtc2 $10,$1\n"
        "nop\n"
        "cop2 0x486012\n"
        "andi $11,$11,0xFFFF\n"
        "sll $14,$14,16\n"
        "or $14,$14,$11\n"
        "sw $14,0($5)\n"
        "andi $13,$13,0xFFFF\n"
        "sll $24,$24,16\n"
        "or $24,$24,$13\n"
        "sw $24,12($5)\n"
        "mfc2 $8,$9\n"
        "mfc2 $9,$10\n"
        "andi $8,$8,0xFFFF\n"
        "sll $12,$12,16\n"
        "or $8,$8,$12\n"
        "sw $8,4($5)\n"
        "andi $15,$15,0xFFFF\n"
        "sll $9,$9,16\n"
        "or $9,$9,$15\n"
        "sw $9,8($5)\n"
        "swc2 $11,16($5)"
        :
        : "r"(lhs), "r"(rhs)
        );
    asm volatile("move $2,$5");
}

// cc: unknown
s32 NormalClip(s32 sxy0, s32 sxy1, s32 sxy2) {
    s32 ret;
    gte_mtc2(sxy0, 12);
    gte_mtc2(sxy2, 14);
    gte_mtc2(sxy1, 13);
    gte_nop();
    gte_nop();
    gte_nclip();
    gte_stopz(ret);
    return ret;
}

// cc: MASPSX
void NormalColor(int *a0, int *a1) {
    RR_GTE_LWC2_PAIR_AT(0, 0, 1, 4, a0);
    RR_GTE_CMD_1NOP(0x4AC8041E);
    RR_GTE_SWC2_AT(22, 0, a1);
}

// cc: MASPSX
void NormalColor3(int *a0, int *a1, int *a2, int *a3, int *a4, int *a5) {
    (void)a4; (void)a5;
    RR_GTE_LWC2_PAIR_AT(0, 0, 1, 4, a0);
    RR_GTE_LWC2_PAIR_AT(2, 0, 3, 4, a1);
    RR_GTE_LWC2_PAIR_AT(4, 0, 5, 4, a2);
    RR_GTE_CMD_1NOP(0x4AD80420);
    RR_GTE_SWC2_RGB012_A3_SP16_20(a3);
}

// cc: MASPSX
void NormalColorCol(int *a0, int *a1, int *a2) {
    RR_GTE_LWC2_PAIR_AT(0, 0, 1, 4, a0);
    RR_GTE_LWC2_AT(6, 0, a1);
    RR_GTE_CMD_1NOP(0x4B08041B);
    RR_GTE_SWC2_AT(22, 0, a2);
}

// cc: MASPSX
void NormalColorCol3(int *a0, int *a1, int *a2, int *a3, int *a4, int *a5, int *a6) {
    (void)a4; (void)a5; (void)a6;
    RR_GTE_LWC2_PAIR_AT(0, 0, 1, 4, a0);
    RR_GTE_LWC2_PAIR_AT(2, 0, 3, 4, a1);
    RR_GTE_LWC2_PAIR_AT(4, 0, 5, 4, a2);
    RR_GTE_LWC2_AT(6, 0, a3);
    RR_GTE_CMD_1NOP(0x4B18043F);
    RR_GTE_SWC2_RGB012_SP(16, 20, 24);
}

// cc: MASPSX
void NormalColorDpq(int *a0, int *a1, int a2, int *a3) {
    RR_GTE_LWC2_PAIR_AT(0, 0, 1, 4, a0);
    RR_GTE_LWC2_AT(6, 0, a1);
    RR_GTE_MTC2(a2, 8);
    RR_GTE_CMD_1NOP(0x4AE80413);
    RR_GTE_SWC2_AT(22, 0, a3);
}

// cc: MASPSX
void NormalColorDpq3(int *a0, int *a1, int *a2, int *a3, int a4, int *a5, int *a6, int *a7) {
    (void)a4; (void)a5; (void)a6; (void)a7;
    RR_GTE_LWC2_PAIR_AT(0, 0, 1, 4, a0);
    RR_GTE_LWC2_PAIR_AT(2, 0, 3, 4, a1);
    RR_GTE_LWC2_PAIR_AT(4, 0, 5, 4, a2);
    RR_GTE_LWC2_AT(6, 0, a3);
    RR_GTE_LWC2_SP(8, 16);
    RR_GTE_CMD_1NOP(0x4AF80416);
    RR_GTE_SWC2_RGB012_SP(20, 24, 28);
}

// cc: PsyQ 4.0
static void OuterProduct(VECTOR *v0, VECTOR *v1, VECTOR *v2, u32 command) {
    u32 diagonal[3];
    s32 i;

    for (i = 0; i < 3; i++) {
        diagonal[i] = port_GteReadControl(PORT_GTE_ROTATION + 2 * i);
        port_GteWriteControl(PORT_GTE_ROTATION + 2 * i, (u32)(&v0->vx)[i]);
    }
    port_GteLoadData(PORT_GTE_IR1, v1, 3);
    port_GteCommand(command);
    port_GteStoreData(PORT_GTE_MAC1, v2, 3);
    for (i = 0; i < 3; i++) {
        port_GteWriteControl(PORT_GTE_ROTATION + 2 * i, diagonal[i]);
    }
}

// cc: gcc-2.7.2-psx
void OuterProduct0(VECTOR* v0, VECTOR* v1, VECTOR* v2) {
    gte_OuterProduct_t(v0, v1, v2, 0);
}

// cc: gcc-2.7.2-psx
void OuterProduct12(VECTOR* v0, VECTOR* v1, VECTOR* v2) {
    gte_OuterProduct_t(v0, v1, v2, 1);
}

// cc: PsyQ 4.0
static s32 Product(s32 a, s32 b) { return (s32)((u32)a * (u32)b) >> 12; }

// cc: unknown
void ReadColorMatrix(volatile u32 *p) {
    asm volatile(
        "cfc2 $8,$16\n"
        "cfc2 $9,$17\n"
        "cfc2 $10,$18\n"
        "cfc2 $11,$19\n"
        "cfc2 $12,$20\n"
        "sw $8,0(%0)\n"
        "sw $9,4(%0)\n"
        "sw $10,8(%0)\n"
        "sw $11,12(%0)\n"
        "sw $12,16(%0)\n"
        "cfc2 $8,$21\n"
        "cfc2 $9,$22\n"
        "cfc2 $10,$23\n"
        "sw $8,20(%0)\n"
        "sw $9,24(%0)\n"
        "sw $10,28(%0)"
        :
        : "r"(p)
        : "$8", "$9", "$10", "$11", "$12");
}

// cc: PsyQ 4.0
s32 ReadGeomScreen(void) { return (s32)port_GteReadControl(PORT_GTE_PLANE); }

// cc: unknown
void ReadLightMatrix(volatile u32 *p) {
    asm volatile(
        "cfc2 $8,$8\n"
        "cfc2 $9,$9\n"
        "cfc2 $10,$10\n"
        "cfc2 $11,$11\n"
        "cfc2 $12,$12\n"
        "sw $8,0(%0)\n"
        "sw $9,4(%0)\n"
        "sw $10,8(%0)\n"
        "sw $11,12(%0)\n"
        "sw $12,16(%0)\n"
        "cfc2 $8,$13\n"
        "cfc2 $9,$14\n"
        "cfc2 $10,$15\n"
        "sw $8,20(%0)\n"
        "sw $9,24(%0)\n"
        "sw $10,28(%0)"
        :
        : "r"(p)
        : "$8", "$9", "$10", "$11", "$12");
}

// cc: unknown
void ReadRotMatrix(volatile u32 *p) {
    asm volatile(
        "cfc2 $8,$0\n"
        "cfc2 $9,$1\n"
        "cfc2 $10,$2\n"
        "cfc2 $11,$3\n"
        "cfc2 $12,$4\n"
        "sw $8,0(%0)\n"
        "sw $9,4(%0)\n"
        "sw $10,8(%0)\n"
        "sw $11,12(%0)\n"
        "sw $12,16(%0)\n"
        "cfc2 $8,$5\n"
        "cfc2 $9,$6\n"
        "cfc2 $10,$7\n"
        "sw $8,20(%0)\n"
        "sw $9,24(%0)\n"
        "sw $10,28(%0)"
        :
        : "r"(p)
        : "$8", "$9", "$10", "$11", "$12");
}

// cc: gcc-2.5.7
void ReadSZfifo3(s32 *sz0, s32 *sz1, s32 *sz2)
{
    gte_stsz3(sz0, sz1, sz2);
}

// cc: PsyQ 4.0
static const s16 *RootEntry(s32 a, s32 *shift) {
    s32 zeroes;
    s32 top;

    port_GteWriteData(PORT_GTE_LZCS, (u32)a);
    zeroes = (s32)port_GteReadData(PORT_GTE_LZCR);
    if (zeroes == 32 || a < 0) {
        return NULL;
    }
    zeroes &= ~1;
    *shift = zeroes;
    /* the number's top eight bits, the first of them at bit 6 or 7 */
    top = (zeroes >= 24) ? a << (zeroes - 24) : a >> (24 - zeroes);
    return &SQRT[top - 0x40];
}

// cc: MASPSX
int RotAverage3(int *a0, int *a1, int *a2, int *a3, int *a4, int *a5, int *a6, int *a7) {
    int v;
    (void)a4; (void)a5; (void)a6; (void)a7;
    RR_GTE_LWC2_PAIR_AT(0, 0, 1, 4, a0);
    RR_GTE_LWC2_PAIR_AT(2, 0, 3, 4, a1);
    RR_GTE_LWC2_PAIR_AT(4, 0, 5, 4, a2);
    RR_GTE_CMD_1NOP(0x4A280030);
    RR_GTE_ROT_AVG3_STORE(a3);
    RR_GTE_OP(0x4B58002D);
    RR_GTE_MFC2(v, 7);
    return v;
}

// cc: MASPSX
int RotAverage4(int *a0, int *a1, int *a2, int *a3, int *a4, int *a5, int *a6, int *a7, int *a8, int *a9) {
    int v;
    (void)a4; (void)a5; (void)a6; (void)a7; (void)a8; (void)a9;
    RR_GTE_LWC2_PAIR_AT(0, 0, 1, 4, a0);
    RR_GTE_LWC2_PAIR_AT(2, 0, 3, 4, a1);
    RR_GTE_LWC2_PAIR_AT(4, 0, 5, 4, a2);
    RR_GTE_CMD_1NOP(0x4A280030);
    RR_GTE_ROT_AVG4_STORE(a3);
    RR_GTE_OP(0x4B68002E);
    RR_GTE_MFC2(v, 7);
    return v;
}

// cc: maspsx
int RotAverageNclip3(const GteShortVector *v0, const GteShortVector *v1,
    const GteShortVector *v2, u32 *sxy0, u32 * volatile sxy1,
    u32 * volatile sxy2, s32 * volatile p, s32 * volatile otz, u32 * volatile flag) {
    register u32 *flagPtr asm("$8");
    register u32 firstFlag asm("$9");
    register u32 *sxy1Ptr asm("$8");
    register u32 *sxy2Ptr asm("$9");
    register s32 *depthPtr asm("$10");
    s32 clip;
    register int zero asm("$0");
    register s32 *averagePtr asm("$9");
    register s32 average asm("$8");
    gte_lwc2_0_0(v0);
    gte_lwc2_1_4(v0);
    gte_lwc2_2_0(v1);
    gte_lwc2_3_4(v1);
    gte_lwc2_4_0(v2);
    gte_lwc2_5_4(v2);
    gte_cop2_hazard_slot();
    gte_rtpt_command();
    flagPtr = flag;
    gte_getflag(firstFlag);
    gte_cop2_hazard_slot();
    *flagPtr = firstFlag;
    gte_nclip_now();
    sxy1Ptr = sxy1;
    sxy2Ptr = sxy2;
    depthPtr = p;
    gte_getmac0(clip);
    gte_cop2_hazard_slot();
    if (clip <= 0) {
        /* Bind a defined value to the architectural zero register.  This keeps
         * the original two-branch rejection path without CPU instruction asm. */
            if (zero == 0) {
            return clip;
        }
    }
positive:
    gte_stsxy3(sxy0, sxy1Ptr, sxy2Ptr);
    gte_stir0(depthPtr);
    gte_cop2_hazard_slot();
    gte_avsz3_command();
    averagePtr = otz;
    gte_getotz(average);
    gte_cop2_hazard_slot();
    *averagePtr = average;
done:
    return clip;
}

// cc: maspsx
int RotAverageNclip4(const GteShortVector *v0, const GteShortVector *v1,
    const GteShortVector *v2, const GteShortVector *v3,
    u32 * volatile sxy0, u32 * volatile sxy1, u32 * volatile sxy2,
    u32 * sxy3, s32 * volatile p, s32 * volatile otz, u32 * volatile flag) {
    register u32 *flagPtr asm("$8");
    u32 firstFlag;
    register u32 *sxy0Ptr asm("$8");
    register u32 *sxy1Ptr asm("$9");
    register u32 *sxy2Ptr asm("$10");
    s32 clip;
    register int zero asm("$0");
    register u32 *sxy3Ptr asm("$8");
    register s32 *scalarOutput asm("$9");
    register u32 *finalFlagPtr asm("$10");
    register u32 finalFlag asm("$11");
    register s32 average asm("$8");
    gte_lwc2_0_0(v0);
    gte_lwc2_1_4(v0);
    gte_lwc2_2_0(v1);
    gte_lwc2_3_4(v1);
    gte_lwc2_4_0(v2);
    gte_lwc2_5_4(v2);
    gte_cop2_hazard_slot();
    gte_rtpt_command();
    flagPtr = flag;
    gte_getflag(firstFlag);
    gte_cop2_hazard_slot();
    *flagPtr = firstFlag;
    gte_nclip_now();
    sxy0Ptr = sxy0;
    sxy1Ptr = sxy1;
    sxy2Ptr = sxy2;
    gte_getmac0(clip);
    gte_cop2_hazard_slot();
    if (clip <= 0) {
        /* Bind a defined value to the architectural zero register.  This keeps
         * the original two-branch rejection path without CPU instruction asm. */
            if (zero == 0) {
            return clip;
        }
    }
positive:
    gte_stsxy3(sxy0Ptr, sxy1Ptr, sxy2Ptr);
    gte_lwc2_0_0(v3);
    gte_lwc2_1_4(v3);
    gte_cop2_hazard_slot();
    gte_rtps_command();
    sxy3Ptr = sxy3;
    scalarOutput = p;
    finalFlagPtr = flag;
    gte_stsxy2(sxy3Ptr);
    gte_getflag(finalFlag);
    gte_stir0(scalarOutput);
    finalFlag |= firstFlag;
    *finalFlagPtr = finalFlag;
    gte_avsz4_command();
    scalarOutput = otz;
    gte_getotz(average);
    gte_cop2_hazard_slot();
    *scalarOutput = average;
done:
    return clip;
}

// cc: PsyQ 4.0
MATRIX *RotMatrixX(s32 r, MATRIX *m) {
    s32 index = (r < 0) ? (s32)(0U - (u32)r) & 0xFFF : r & 0xFFF;
    s32 sine = (r < 0) ? -rcossin_tbl[2 * index] : rcossin_tbl[2 * index];
    s32 cosine = rcossin_tbl[2 * index + 1];
    s32 column;

    for (column = 0; column < 3; column++) {
        s32 upper = m->m[1][column];
        s32 lower = m->m[2][column];

        m->m[1][column] =
            (s16)((s32)((u32)cosine * (u32)upper - (u32)sine * (u32)lower) >>
                  12);
        m->m[2][column] =
            (s16)((s32)((u32)cosine * (u32)lower + (u32)sine * (u32)upper) >>
                  12);
    }
    return m;
}

// cc: maspsx
GteMatrix *RotMatrixY(s32 angle, GteMatrix *m) {
    unsigned long long product;
    unsigned low;
    register s32 a asm("$15") = angle;
    register GteMatrix *ret = m;
    register s32 packed asm("$25");
    register s32 temp asm("$24");
    register s32 scratch asm("$14");
    register s32 cosine asm("$8");
    register s32 negative_sine asm("$9");
    register s32 x0 asm("$10");
    register s32 x1 asm("$11");
    register s32 x2 asm("$12");
    register s32 z0 asm("$13");
    asm volatile("" : "=r"(a), "=r"(ret) : "0"(a), "1"(ret));
    /* The second factor is -sin(angle), simplifying the row updates. */
    packed = a & 0xfff;
    if (a < 0) {
        a = 0U - a;
        /* INT_MIN wraps to table offset zero after the unsigned shift. */
        if (a < 0)
            asm volatile("" : : : "15");
        else
            a &= 0xfff;
        asm volatile("" : : : "24");
        temp = a << 2;
        packed = GTE_SINE_WORD_AT_OFFSET(temp);
        scratch = packed << 16;
        asm volatile("" : "=r"(scratch) : "0"(scratch));
        negative_sine = scratch >> 16;
        cosine = packed >> 16;
    } else {
        temp = packed << 2;
        packed = GTE_SINE_WORD_AT_OFFSET(temp);
        temp = packed << 16;
        asm volatile("" : "=r"(temp) : "0"(temp));
        a = temp >> 16;
        negative_sine = 0U - a;
        cosine = packed >> 16;
        asm volatile("" : "=r"(cosine) : "0"(cosine));
    }
    x0 = m->m[0][0];
    z0 = m->m[2][0];
    asm volatile("" : : "r"(x0), "r"(z0));
    product = GTE_MULTU(cosine, x0);
    x1 = m->m[0][1];
    asm volatile("" : : "r"(x1) : "memory");
    scratch = m->m[2][1];
    asm volatile("" : "=l"(low) : "x"(product));
    temp = low;
    asm volatile("" : "=r"(temp) : "0"(temp));
    x2 = m->m[0][2];
    asm volatile("" : : "r"(x2) : "memory");
    a = m->m[2][2];
    asm volatile("" : : "r"(temp), "r"(x2), "r"(a));
    product = GTE_MULTU(negative_sine, z0);
    PE1_NOP_DEP("x", product);
    PE1_NOP_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    packed = low;
    asm volatile("" : "=r"(temp), "=r"(packed) : "0"(temp), "1"(packed));
    packed = temp - packed;
    temp = packed >> 12;
    asm volatile("" : : "r"(temp));
    m->m[0][0] = temp;
    product = GTE_MULTU(cosine, x1);
    PE1_NOP_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    temp = low;
    asm volatile("" : "=r"(temp) : "0"(temp));
    product = GTE_MULTU(negative_sine, scratch);
    PE1_NOP_DEP("x", product);
    PE1_NOP_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    packed = low;
    asm volatile("" : "=r"(temp), "=r"(packed) : "0"(temp), "1"(packed));
    packed = temp - packed;
    temp = packed >> 12;
    asm volatile("" : : "r"(temp));
    m->m[0][1] = temp;
    product = GTE_MULTU(cosine, x2);
    PE1_NOP_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    temp = low;
    asm volatile("" : "=r"(temp) : "0"(temp));
    product = GTE_MULTU(negative_sine, a);
    PE1_NOP_DEP("x", product);
    PE1_NOP_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    packed = low;
    asm volatile("" : "=r"(temp), "=r"(packed) : "0"(temp), "1"(packed));
    packed = temp - packed;
    temp = packed >> 12;
    asm volatile("" : : "r"(temp));
    m->m[0][2] = temp;
    product = GTE_MULTU(negative_sine, x0);
    PE1_NOP_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    temp = low;
    asm volatile("" : "=r"(temp) : "0"(temp));
    product = GTE_MULTU(cosine, z0);
    PE1_NOP_DEP("x", product);
    PE1_NOP_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    packed = low;
    asm volatile("" : "=r"(temp), "=r"(packed) : "0"(temp), "1"(packed));
    packed = temp + packed;
    temp = packed >> 12;
    asm volatile("" : : "r"(temp));
    m->m[2][0] = temp;
    product = GTE_MULTU(negative_sine, x1);
    PE1_NOP_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    temp = low;
    asm volatile("" : "=r"(temp) : "0"(temp));
    product = GTE_MULTU(cosine, scratch);
    PE1_NOP_DEP("x", product);
    PE1_NOP_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    packed = low;
    asm volatile("" : "=r"(temp), "=r"(packed) : "0"(temp), "1"(packed));
    packed = temp + packed;
    temp = packed >> 12;
    asm volatile("" : : "r"(temp));
    m->m[2][1] = temp;
    product = GTE_MULTU(negative_sine, x2);
    PE1_NOP_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    temp = low;
    product = GTE_MULTU(cosine, a);
    PE1_NOP_DEP("x", product);
    PE1_NOP_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    packed = low;
    asm volatile("" : "=r"(temp), "=r"(packed) : "0"(temp), "1"(packed));
    packed = temp + packed;
    temp = packed >> 12;
    m->m[2][2] = temp;
    PE1_NOP();
    return ret;
}

// cc: maspsx
GteMatrix *RotMatrixYXZ(GteShortVector *angles, GteMatrix *matrix) {
    register GteMatrix *result;
    unsigned long long product;
    unsigned low;
    register s32 cx asm("$8");
    register s32 cy asm("$9");
    register s32 cz asm("$10");
    register s32 sx asm("$11");
    register s32 sy asm("$12");
    register s32 sz asm("$13");
    register s32 value asm("$14");
    register s32 angle asm("$15");
    register s32 temp asm("$24");
    register s32 word asm("$25");
    /* Decode packed sine/cosine for each signed angle. */
    angle = angles->x;
    result = matrix;
    word = angle & 0xFFF;
    if (angle < 0) {
    angle = 0U - angle;
    if (angle < 0)
        asm volatile("" : : : "15");
    else
        angle &= 0xfff;
    asm volatile("" : : : "24");

    temp = angle << 2;
    word = GTE_SINE_WORD_AT_OFFSET(temp);
    PE1_NOP_MEMORY_DEP("r", word);
    value = word << 16;
    value = value >> 16;
    sx = 0U - value;
    cx = word >> 16;
    } else {
    temp = word << 2;
        word = GTE_SINE_WORD_AT_OFFSET(temp);
        PE1_NOP_MEMORY_DEP("r", word);
        temp = word << 16;
        sx = temp >> 16;
        value = 0U - sx;
        cx = word >> 16;
        asm volatile("" : "=r"(cx) : "0"(cx));
    }
x_ready:;
    angle = angles->y;
    word = angle & 0xFFF;
    if (angle < 0) {
    angle = 0U - angle;
    if (angle < 0)
        asm volatile("" : : : "15");
    else
        angle &= 0xfff;
    asm volatile("" : : : "24");

    temp = angle << 2;
    word = GTE_SINE_WORD_AT_OFFSET(temp);
    PE1_NOP_MEMORY_DEP("r", word);
    temp = word << 16;
    temp = temp >> 16;
    sy = 0U - temp;
    cy = word >> 16;
    } else {
    temp = word << 2;
        word = GTE_SINE_WORD_AT_OFFSET(temp);
        PE1_NOP_MEMORY_DEP("r", word);
        temp = word << 16;
        sy = temp >> 16;
        cy = word >> 16;
        asm volatile("" : "=r"(cy) : "0"(cy));
    }
y_ready:;
    product = GTE_MULTU(sy, cx);
    angle = angles->z;
    matrix->m[1][2] = value;
    asm volatile("" : "=l"(low) : "x"(product));
    temp = low;
    asm volatile("" : "=r"(temp) : "0"(temp));
    value = temp >> 12;
    product = GTE_MULTU(cy, cx);
    asm volatile("" : : "x"(product) : "memory");
    matrix->m[0][2] = value;
    word = angle & 0xFFF;
    if (angle < 0) {
    asm volatile("" : "=l"(low) : "x"(product));
    temp = low;
    asm volatile("" : "=r"(temp) : "0"(temp));
    value = temp >> 12;
    matrix->m[2][2] = value;
    angle = 0U - angle;
    asm volatile("" : "=r"(angle) : "0"(angle));
    if (angle < 0)
        asm volatile("" : : : "15");
    else
        angle &= 0xfff;
    asm volatile("" : : : "24");

    temp = angle << 2;
    word = GTE_SINE_WORD_AT_OFFSET(temp);
    PE1_NOP_MEMORY_DEP("r", word);
    temp = word << 16;
    temp = temp >> 16;
    sz = 0U - temp;
    cz = word >> 16;
    } else {
    asm volatile("" : "=l"(low) : "x"(product));
        angle = low;
        asm volatile("" : "=r"(angle) : "0"(angle));
        value = angle >> 12;
        matrix->m[2][2] = value;
        asm volatile("" : : "m"(matrix->m[2][2]) : "memory");
        temp = word << 2;
        word = GTE_SINE_WORD_AT_OFFSET(temp);
        PE1_NOP_MEMORY_DEP("r", word);
        temp = word << 16;
        sz = temp >> 16;
        cz = word >> 16;
        asm volatile("" : "=r"(cz) : "0"(cz));
    }
z_ready:;
    product = GTE_MULTU(sz, cx);
    PE1_NOP_MEMORY_DEP("x", product);
    PE1_NOP_MEMORY_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    angle = low;
    asm volatile("" : "=r"(angle) : "0"(angle));
    value = angle >> 12;
    matrix->m[1][0] = value;
    asm volatile("" : : "m"(matrix->m[1][0]) : "memory");
    product = GTE_MULTU(cz, cx);
    PE1_NOP_MEMORY_DEP("x", product);
    PE1_NOP_MEMORY_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    angle = low;
    asm volatile("" : "=r"(angle) : "0"(angle));
    value = angle >> 12;
    PE1_NOP_MEMORY_DEP("r", value);
    product = GTE_MULTU(sy, sx);
    matrix->m[1][1] = value;
    PE1_NOP_MEMORY_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    angle = low;
    asm volatile("" : "=r"(angle) : "0"(angle));
    temp = angle >> 12;
    product = GTE_MULTU(temp, sz);
    PE1_NOP_MEMORY_DEP("x", product);
    PE1_NOP_MEMORY_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    angle = low;
    asm volatile("" : "=r"(angle) : "0"(angle));
    value = angle >> 12;
    PE1_NOP_MEMORY_DEP("r", value);
    product = GTE_MULTU(cy, cz);
    PE1_NOP_MEMORY_DEP("x", product);
    PE1_NOP_MEMORY_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    angle = low;
    asm volatile("" : "=r"(angle) : "0"(angle));
    word = angle >> 12;
    angle = word + value;
    asm volatile("" : "=r"(angle) : "0"(angle));
    product = GTE_MULTU(cy, sz);
    matrix->m[0][0] = angle;
    PE1_NOP_MEMORY_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    value = low;
    asm volatile("" : "=r"(value) : "0"(value));
    word = value >> 12;
    angle = 0U - word;
    asm volatile("" : "=r"(angle) : "0"(angle));
    product = GTE_MULTU(temp, cz);
    PE1_NOP_MEMORY_DEP("x", product);
    PE1_NOP_MEMORY_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    value = low;
    asm volatile("" : "=r"(value) : "0"(value));
    word = value >> 12;
    value = angle + word;
    asm volatile("" : "=r"(value) : "0"(value));
    product = GTE_MULTU(cy, sx);
    matrix->m[0][1] = value;
    PE1_NOP_MEMORY_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    angle = low;
    asm volatile("" : "=r"(angle) : "0"(angle));
    temp = angle >> 12;
    product = GTE_MULTU(temp, cz);
    PE1_NOP_MEMORY_DEP("x", product);
    PE1_NOP_MEMORY_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    angle = low;
    asm volatile("" : "=r"(angle) : "0"(angle));
    value = angle >> 12;
    PE1_NOP_MEMORY_DEP("r", value);
    product = GTE_MULTU(sy, sz);
    PE1_NOP_MEMORY_DEP("x", product);
    PE1_NOP_MEMORY_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    angle = low;
    asm volatile("" : "=r"(angle) : "0"(angle));
    word = angle >> 12;
    angle = word + value;
    asm volatile("" : "=r"(angle) : "0"(angle));
    product = GTE_MULTU(sy, cz);
    matrix->m[2][1] = angle;
    PE1_NOP_MEMORY_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    value = low;
    asm volatile("" : "=r"(value) : "0"(value));
    word = value >> 12;
    angle = 0U - word;
    asm volatile("" : "=r"(angle) : "0"(angle));
    product = GTE_MULTU(temp, sz);
    PE1_NOP_MEMORY_DEP("x", product);
    PE1_NOP_MEMORY_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    value = low;
    asm volatile("" : "=r"(value) : "0"(value));
    word = value >> 12;
    value = angle + word;
    matrix->m[2][0] = value;
    PE1_NOP_MEMORY_DEP("r", value);
    return result;
}

// cc: GCC 2.7.
extern void *RotMatrixZ(int r, void *m)
{
    (void)r;
    return m;
}

// cc: maspsx
GteMatrix *RotMatrixZYX(GteShortVector *angles, GteMatrix *matrix) {
    register GteMatrix *result;
    unsigned long long product;
    unsigned low;
    register s32 cx asm("$8");
    register s32 cy asm("$9");
    register s32 cz asm("$10");
    register s32 sx asm("$11");
    register s32 sy asm("$12");
    register s32 sz asm("$13");
    register s32 value asm("$14");
    register s32 angle asm("$15");
    register s32 temp asm("$24");
    register s32 word asm("$25");
    /* Decode packed sine/cosine for each signed angle. */
    angle = angles->x;
    result = matrix;
    word = angle & 0xFFF;
    if (angle < 0) {
    angle = 0U - angle;
    if (angle < 0)
        asm volatile("" : : : "15");
    else
        angle &= 0xfff;
    asm volatile("" : : : "24");

    temp = angle << 2;
    word = GTE_SINE_WORD_AT_OFFSET(temp);
    PE1_NOP_MEMORY_DEP("r", word);
    value = word << 16;
    value = value >> 16;
    sx = 0U - value;
    cx = word >> 16;
    } else {
    temp = word << 2;
        word = GTE_SINE_WORD_AT_OFFSET(temp);
        PE1_NOP_MEMORY_DEP("r", word);
        temp = word << 16;
        sx = temp >> 16;
        cx = word >> 16;
        asm volatile("" : "=r"(cx) : "0"(cx));
    }
x_ready:;
    angle = angles->y;
    word = angle & 0xFFF;
    if (angle < 0) {
    angle = 0U - angle;
    if (angle < 0)
        asm volatile("" : : : "15");
    else
        angle &= 0xfff;
    asm volatile("" : : : "24");

    temp = angle << 2;
    word = GTE_SINE_WORD_AT_OFFSET(temp);
    PE1_NOP_MEMORY_DEP("r", word);
    value = word << 16;
    value = value >> 16;
    sy = 0U - value;
    cy = word >> 16;
    } else {
    temp = word << 2;
        word = GTE_SINE_WORD_AT_OFFSET(temp);
        PE1_NOP_MEMORY_DEP("r", word);
        value = word << 16;
        sy = value >> 16;
        value = 0U - sy;
        cy = word >> 16;
        asm volatile("" : "=r"(cy) : "0"(cy));
    }
y_ready:;
    product = GTE_MULTU(sx, cy);
    angle = angles->z;
    matrix->m[2][0] = value;
    asm volatile("" : "=l"(low) : "x"(product));
    temp = low;
    asm volatile("" : "=r"(temp) : "0"(temp));
    value = temp >> 12;
    product = GTE_MULTU(cx, cy);
    asm volatile("" : : "x"(product) : "memory");
    matrix->m[2][1] = value;
    word = angle & 0xFFF;
    if (angle < 0) {
    asm volatile("" : "=l"(low) : "x"(product));
    temp = low;
    asm volatile("" : "=r"(temp) : "0"(temp));
    value = temp >> 12;
    matrix->m[2][2] = value;
    angle = 0U - angle;
    asm volatile("" : "=r"(angle) : "0"(angle));
    if (angle < 0)
        asm volatile("" : : : "15");
    else
        angle &= 0xfff;
    asm volatile("" : : : "24");

    temp = angle << 2;
    word = GTE_SINE_WORD_AT_OFFSET(temp);
    PE1_NOP_MEMORY_DEP("r", word);
    temp = word << 16;
    temp = temp >> 16;
    sz = 0U - temp;
    cz = word >> 16;
    } else {
    asm volatile("" : "=l"(low) : "x"(product));
        angle = low;
        asm volatile("" : "=r"(angle) : "0"(angle));
        value = angle >> 12;
        matrix->m[2][2] = value;
        asm volatile("" : : "m"(matrix->m[2][2]) : "memory");
        temp = word << 2;
        word = GTE_SINE_WORD_AT_OFFSET(temp);
        PE1_NOP_MEMORY_DEP("r", word);
        temp = word << 16;
        sz = temp >> 16;
        cz = word >> 16;
        asm volatile("" : "=r"(cz) : "0"(cz));
    }
z_ready:;
    product = GTE_MULTU(cy, cz);
    PE1_NOP_MEMORY_DEP("x", product);
    PE1_NOP_MEMORY_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    angle = low;
    asm volatile("" : "=r"(angle) : "0"(angle));
    value = angle >> 12;
    matrix->m[0][0] = value;
    asm volatile("" : : "m"(matrix->m[0][0]) : "memory");
    product = GTE_MULTU(sz, cy);
    PE1_NOP_MEMORY_DEP("x", product);
    PE1_NOP_MEMORY_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    angle = low;
    asm volatile("" : "=r"(angle) : "0"(angle));
    value = angle >> 12;
    PE1_NOP_MEMORY_DEP("r", value);
    product = GTE_MULTU(sx, sy);
    matrix->m[1][0] = value;
    PE1_NOP_MEMORY_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    angle = low;
    asm volatile("" : "=r"(angle) : "0"(angle));
    temp = angle >> 12;
    product = GTE_MULTU(temp, cz);
    PE1_NOP_MEMORY_DEP("x", product);
    PE1_NOP_MEMORY_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    angle = low;
    asm volatile("" : "=r"(angle) : "0"(angle));
    value = angle >> 12;
    PE1_NOP_MEMORY_DEP("r", value);
    product = GTE_MULTU(sz, cx);
    PE1_NOP_MEMORY_DEP("x", product);
    PE1_NOP_MEMORY_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    angle = low;
    asm volatile("" : "=r"(angle) : "0"(angle));
    word = angle >> 12;
    angle = value - word;
    asm volatile("" : "=r"(angle) : "0"(angle));
    product = GTE_MULTU(cx, cz);
    matrix->m[0][1] = angle;
    PE1_NOP_MEMORY_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    value = low;
    asm volatile("" : "=r"(value) : "0"(value));
    angle = value >> 12;
    PE1_NOP_MEMORY_DEP("r", angle);
    product = GTE_MULTU(temp, sz);
    PE1_NOP_MEMORY_DEP("x", product);
    PE1_NOP_MEMORY_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    value = low;
    asm volatile("" : "=r"(value) : "0"(value));
    word = value >> 12;
    value = word + angle;
    asm volatile("" : "=r"(value) : "0"(value));
    product = GTE_MULTU(sy, cx);
    matrix->m[1][1] = value;
    PE1_NOP_MEMORY_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    angle = low;
    asm volatile("" : "=r"(angle) : "0"(angle));
    temp = angle >> 12;
    product = GTE_MULTU(temp, cz);
    PE1_NOP_MEMORY_DEP("x", product);
    PE1_NOP_MEMORY_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    angle = low;
    asm volatile("" : "=r"(angle) : "0"(angle));
    value = angle >> 12;
    PE1_NOP_MEMORY_DEP("r", value);
    product = GTE_MULTU(sx, sz);
    PE1_NOP_MEMORY_DEP("x", product);
    PE1_NOP_MEMORY_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    angle = low;
    asm volatile("" : "=r"(angle) : "0"(angle));
    word = angle >> 12;
    angle = value + word;
    asm volatile("" : "=r"(angle) : "0"(angle));
    product = GTE_MULTU(sx, cz);
    matrix->m[0][2] = angle;
    PE1_NOP_MEMORY_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    value = low;
    asm volatile("" : "=r"(value) : "0"(value));
    angle = value >> 12;
    PE1_NOP_MEMORY_DEP("r", angle);
    product = GTE_MULTU(temp, sz);
    PE1_NOP_MEMORY_DEP("x", product);
    PE1_NOP_MEMORY_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    value = low;
    asm volatile("" : "=r"(value) : "0"(value));
    word = value >> 12;
    value = word - angle;
    matrix->m[1][2] = value;
    PE1_NOP_MEMORY_DEP("r", value);
    return result;
}

// cc: gcc-2.7.2-psx
void SetBackColor(long rbk, long gbk, long bbk) {
    rbk <<= 4;
    gbk <<= 4;
    bbk <<= 4;
    gte_ldbkdir(rbk, gbk, bbk);
}

// cc: gcc-2.7.2-psx
void SetColorMatrix(MATRIX* m) {
    gte_ldmatrix_t(m, 16, 17, 18, 19, 20);
}

// cc: gcc-2.7.2-psx
void SetDQA(int r0)
{
    gte_ldDQA(r0);
}

// cc: gcc-2.7.2-psx
void SetDQB(int r0)
{
    gte_ldDQB(r0);
}

// cc: gcc-2.7.2-psx
void SetData32(int r0)
{
    gte_ldlzc(r0);
}

// cc: GCC 2.7.
extern void SetFarColor(int r, int g, int b)
{
    r <<= 4;
    g <<= 4;
    b <<= 4;
#if defined(__mips__)
    __asm__ volatile("ctc2 %0,$21" : : "r"(r));
    __asm__ volatile("ctc2 %0,$22" : : "r"(g));
    __asm__ volatile("ctc2 %0,$23" : : "r"(b));
#else
    (void)r; (void)g; (void)b;
#endif
}

// cc: GCC 2.7.
extern void SetFogNear(long a, long h)
{
    SetDQA(-(a * 0x140) / h);   /* 0x140 = 320 */
    SetDQB(0x1400000);
}

// cc: maspsx
void SetFogNearFar(int near, int far, int h) {
    int range;
    int depth_scale;
    int dqa;
    int dqb_base;
    int dqb;
    int h_reg;
    range = far - near;
    h_reg = h;
    if (range < 100) {
        return;
    }

    depth_scale = (-near * far) / range;
    dqb_base = (far << 12) / range;
    dqa = (depth_scale << 8) / h_reg;
    dqb = dqb_base << 12;

    if (dqa < -0x8000) {
        dqa = -0x8000;
    }
    if (dqa > 0x7FFF) {
        dqa = 0x7FFF;
    }

    SetDQA(dqa);
    SetDQB(dqb);
}

// cc: gcc-2.7.2-psx
void SetGeomOffset(long ofx, long ofy) {
    ofx <<= 16;
    ofy <<= 16;
    gte_ldofxy(ofx, ofy);
}

// cc: GCC 2.7.
extern void SetGeomScreen(int h)
{
#if defined(__mips__)
    __asm__ volatile("ctc2 %0,$26" : : "r"(h));
#else
    (void)h;
#endif
}

// cc: gcc-2.7.2-psx
void SetIR0(int r0)
{
    gte_lddp(r0);
}

// cc: gcc-2.7.2-psx
void SetIR123(int r0, int r1, int r2)
{
    gte_ldsv_(r0,r1,r2);
}

// cc: gcc-2.7.2-psx
void SetLightMatrix(MATRIX* m) {
    gte_ldmatrix_t(m, 8, 9, 10, 11, 12);
}

// cc: gcc-2.7.2-psx
void SetMAC123(int r0, int r1, int r2)
{
    gte_ldMAC1(r0);
    gte_ldMAC2(r1);
    gte_ldMAC3(r2);
}

// cc: unknown
void *SetMulMatrix(s32 *matrix, void *src) {
    asm volatile(
        "lw $8,0(%0)\n"
        "lw $9,4(%0)\n"
        "lw $10,8(%0)\n"
        "lw $11,12(%0)\n"
        "lw $12,16(%0)\n"
        "ctc2 $8,$0\n"
        "ctc2 $9,$1\n"
        "ctc2 $10,$2\n"
        "ctc2 $11,$3\n"
        "ctc2 $12,$4\n"
        "lhu $8,0($5)\n"
        "lw $9,4($5)\n"
        "lw $10,12($5)\n"
        "lui $1,0xFFFF\n"
        "and $9,$9,$1\n"
        "or $8,$8,$9\n"
        "mtc2 $8,$0\n"
        "mtc2 $10,$1\n"
        "nop\n"
        "cop2 0x486012\n"
        "lhu $8,2($5)\n"
        "lw $9,8($5)\n"
        "lh $10,14($5)\n"
        "sll $9,$9,16\n"
        "or $8,$8,$9\n"
        "mfc2 $11,$9\n"
        "mfc2 $12,$10\n"
        "mfc2 $13,$11\n"
        "mtc2 $8,$0\n"
        "mtc2 $10,$1\n"
        "nop\n"
        "cop2 0x486012\n"
        "lhu $8,4($5)\n"
        "lw $9,8($5)\n"
        "lw $10,16($5)\n"
        "lui $1,0xFFFF\n"
        "and $9,$9,$1\n"
        "or $8,$8,$9\n"
        "mfc2 $14,$9\n"
        "mfc2 $15,$10\n"
        "mfc2 $24,$11\n"
        "mtc2 $8,$0\n"
        "mtc2 $10,$1\n"
        "nop\n"
        "cop2 0x486012\n"
        "andi $11,$11,0xFFFF\n"
        "sll $14,$14,16\n"
        "or $14,$14,$11\n"
        "andi $13,$13,0xFFFF\n"
        "sll $24,$24,16\n"
        "or $24,$24,$13\n"
        "mfc2 $8,$9\n"
        "mfc2 $9,$10\n"
        "mfc2 $10,$11\n"
        "andi $8,$8,0xFFFF\n"
        "sll $12,$12,16\n"
        "or $8,$8,$12\n"
        "andi $15,$15,0xFFFF\n"
        "sll $9,$9,16\n"
        "or $9,$9,$15\n"
        "ctc2 $14,$0\n"
        "ctc2 $8,$1\n"
        "ctc2 $9,$2\n"
        "ctc2 $24,$3\n"
        "ctc2 $10,$4"
        :
        : "r"(matrix), "r"(src)
        );
    asm volatile("move $2,$4");
}

// cc: gcc-2.7.2-psx
void SetRGBfifo(int r0, int r1, int r2)
{
    gte_ldrgb1(r0);
    gte_ldrgb2(r1);
    gte_ldrgb3(r2);
}

// cc: gcc-2.7.2-psx
void SetRii(int r0, int r1, int r2)
{
    gte_SetRii(r0, r1, r2);
}

// cc: gcc-2.7.2-psx
void SetSXSYfifo(int r0, int r1, int r2)
{
    gte_ldsxy0(r0);
    gte_ldsxy1(r1);
    gte_ldsxy2(r2);
}

// cc: gcc-2.7.2-psx
void SetSZfifo3(int r0, int r1, int r2)
{
    gte_ldsz3(r0,r1,r2);
}

// cc: gcc-2.7.2-psx
void SetSZfifo4(int r0, int r1, int r2, int r3)
{
    gte_ldsz4(r0,r1,r2,r3);
}

// cc: gcc-2.7.2-psx
void SetVertex0(SVECTOR* r0)
{
    gte_ldv0(r0);
}

// cc: gcc-2.7.2-psx
void SetVertex1(SVECTOR* r0)
{
    gte_ldv1(r0);
}

// cc: gcc-2.7.2-psx
void SetVertex2(SVECTOR* r0)
{
    gte_ldv2(r0);
}

// cc: gcc-2.7.2-psx
void SetVertexTri(SVECTOR* r0, SVECTOR* r1, SVECTOR* r2)
{
    gte_ldv3(r0, r1, r2);
}

// cc: PsyQ 4.0
static void SineAndCosine(s32 angle, s32 *sine, s32 *cosine) {
    s32 index = (angle < 0) ? (s32)(0U - (u32)angle) & 0xFFF : angle & 0xFFF;

    *sine = (angle < 0) ? -rcossin_tbl[2 * index] : rcossin_tbl[2 * index];
    *cosine = rcossin_tbl[2 * index + 1];
}

// cc: gcc-2.7.2-psx
VECTOR* Square0(VECTOR* v0, VECTOR* v1) {
    /* Without the pin GCC copies v1 to $v0 up front and stores through it. */
    register VECTOR* out asm("$5") = v1;

    gte_ldlvl(v0);
    gte_sqr0_b();
    gte_stlvnl(out);
    return out;
}

// cc: gcc-2.7.2-psx
VECTOR* Square12(VECTOR* v0, VECTOR* v1) {
    /* Without the pin GCC copies v1 to $v0 up front and stores through it. */
    register VECTOR* out asm("$5") = v1;

    gte_ldlvl(v0);
    gte_sqr12_b();
    gte_stlvnl(out);
    return out;
}

// cc: PsyQ 4.0
s32 SquareRoot0(s32 a) {
    s32 shift;
    const s16 *entry = RootEntry(a, &shift);

    if (!entry) {
        return 0;
    }
    return (s32)((u32)(*entry << ((31 - shift) >> 1)) >> 12);
}

// cc: unknown
s32 SquareRoot12(s32 square) {
    s32 bits;
    s32 shift;
    s32 value;
    s32 ret;

    if (square == 0) {
        return 0;
    }

    bits = 8 - Lzc(square);
    if (bits >= 0) {
        shift = bits >> 1;
        value = square >> (shift * 2);
    } else {
        shift = (bits >> 1) + 1;
        value = square << -(((bits >> 1) + 1) * 2);
    }

    shift -= 6;
    if (shift < 0) {
        ret = CordicRotate(value) >> -shift;
    } else {
        ret = CordicRotate(value) << shift;
    }

    return ret;
}

// cc: maspsx
GteMatrix *TransMatrix(GteMatrix *m, const GteVector *v) {
    register int x asm("$8") = v->x;
    register int y asm("$9") = v->y;
    register int z asm("$10") = v->z;
    GteMatrix *ret;
    m->t[0] = x;
    m->t[1] = y;
    m->t[2] = z;

    /* Finish the translation stores before copying the matrix pointer. */
    asm volatile("" : "=r"(m) : "0"(m), "m"(m->t[0]), "m"(m->t[1]), "m"(m->t[2]));
    ret = m;
    /* Keep the pointer copy ahead of the return branch. */
    asm volatile("" : "=r"(ret) : "0"(ret));
    return ret;
}

// cc: unknown
void TransformCollisionVector(const s16 *in, s32 *out) {
    asm volatile(
        "lw $8,0(%0)\n"
        "lw $9,4(%0)\n"
        "mtc2 $8,$0\n"
        "mtc2 $9,$1\n"
        "nop\n"
        "cop2 0x486012\n"
        "swc2 $9,0($5)\n"
        "swc2 $10,4($5)\n"
        "swc2 $11,8($5)"
        :
        : "r"(in), "r"(out)
        );
    asm volatile("move $2,$6");
}

// cc: unknown
Matrix *TransposeMatrix(Matrix *m0, Matrix *m1) {
    s16 *srcp = (s16 *)m0;
    s16 *dstp = (s16 *)m1;
    Matrix *ret;
    s32 value0;
    s32 value1;
    s32 value2;

    value0 = srcp[0];
    __asm__ volatile("" : "=r"(value0) : "0"(value0) : "$2", "$3", "$6", "$7", "$8");
    ret = m1;
    dstp[0] = value0;
    value1 = srcp[3];
    __asm__ volatile("" : "=r"(ret), "=r"(value1), "=r"(value2) : "0"(ret), "1"(value1) : "$3", "$6", "$7", "$8", "$9");
    value0 = srcp[6];
    dstp[1] = value1;
    value2 = srcp[1];
    dstp[2] = value0;
    value1 = srcp[4];
    dstp[3] = value2;
    value0 = srcp[7];
    dstp[4] = value1;
    value2 = srcp[2];
    dstp[5] = value0;
    value1 = srcp[5];
    dstp[6] = value2;
    value0 = srcp[8];
    dstp[7] = value1;
    dstp[8] = value0;
    return ret;
}

// cc: GCC 2.7.
extern long VectorNormal(void *v0, void *v1)
{
    int *d = (int *)v1; (void)v0; d[0] = d[1] = d[2] = 0; return 0;
}

// cc: GCC 2.7.
extern long VectorNormalS(void *v0, void *v1)
{
    short *d = (short *)v1; (void)v0; d[0] = d[1] = d[2] = 0; return 0;
}

// cc: GCC 2.7.
extern long VectorNormalSS(void *v0, void *v1)
{
    short *d = (short *)v1; (void)v0; d[0] = d[1] = d[2] = 0; return 0;
}

// cc: maspsx
int __attribute__((section(".text.ratan2"))) ratan2(int y, int x) {
    int negative_x = 0;
    int negative_y = 0;
    int index;
    register int angle asm("$3");
    int result;
    int y_less_than_x;
    if (x < 0) { negative_x = 1; x = (int)(0u - x); }
    if (y < 0) { negative_y = 1; y = (int)(0u - y); }
    y_less_than_x = y < x;
    if (x == 0) {
        result = 0;
        if (y == 0) return result;
        asm volatile("" : "=r"(x));
        y_less_than_x = y < x;
    }
    if (y_less_than_x) {
        if (y & 0x7FE00000) {
            y = y / (x >> 10);
            index = y << 1;
            /* Keep the shift before the jump; GAS fills its delay slot. */
            asm volatile("" : : "r"(index));
        }
        else {
            y = (int)(y << 10) / x;
            index = y << 1;
        }
        {
            GteAtanEntryAddress at;
            at.entry = atan_table;
            at.word += index;
            angle = *at.entry;
        }
    } else {
        if (x & 0x7FE00000) {
            y = x / (y >> 10);
            index = y << 1;
            asm volatile("" : : "r"(index));
        }
        else {
            y = (int)(x << 10) / y;
            index = y << 1;
        }
        {
            GteAtanEntryAddress at;
            at.entry = atan_table;
            at.word += index;
            angle = *at.entry;
        }
        angle = 1024 - angle;
    }
    if (negative_x) angle = 2048 - angle;
    if (negative_y) angle = -angle;
    result = angle;
done:
    return result;
}

// cc: GCC 2.7.
extern void _patch_gte(void)
{
    EnterCriticalSection();
    (void)_gte_patch_text;
    FlushCache();
    ExitCriticalSection();
}

// cc: GCC 2.7.
extern int ccos(int a)
{
    int s, c;
    if (a < 0) a = -a;
    a = a % 0x1000;
    if (a >= 0 && a < 0x400)             { int r; csincos(a, &s, &c); r = c;
                                           /* MATCH (W51-A6, 12 -> PASS 49/49): the FIRST
                                            * quadrant arm and the LAST one are byte-identical
                                            * tails ({addiu a1; jal; addiu a2; lw c}), so gcc's
                                            * cross_jump merges arm 1 INTO arm 4 and our body
                                            * comes out 6 insns short.  Retail keeps them
                                            * separate.  NO source spelling reaches it (12
                                            * measured: if/else-if, result funnel, per-arm
                                            * temps, signed compares, fall-through arm 4,
                                            * s-aliasing) -- every one compiles byte-identical
                                            * at 43 insns.  The zero-insn VOID-TAIL FENCE is
                                            * the sanctioned cross-jump DE-MERGER (w47-a1/a4/a5
                                            * fence family); it must sit AFTER the `r = c` load
                                            * so arm 1 keeps its OWN `lw c` (the fence before
                                            * the load leaves the load shared: 48/49, 1 diff),
                                            * and it must be the VOID `"i"(0)` form -- an
                                            * `"r"(c)` fence pins c in a temp and costs the
                                            * oracle's `lw v0` an extra `addu v0,a3,zero`
                                            * (49/49 but 4 diffs). */
                                           __asm__("" : : "i"(0)); return r; }
    if (a >= 0x400 && a < 0x800)   { csincos(0x7ff - a, &s, &c);  return -c; }
    if (a >= 0x800 && a < 0xc00)   { csincos(a - 0x800, &s, &c);  return -c; }
    if (a >= 0xc00 && a < 0x1000)   { csincos(0xfff - a, &s, &c);  return c;  }
    /* MATCH (w59-a10 BRANCH-TARGET AUDIT): the tail used to be an explicit
       `return c;` after the four arms.  That gated PASS (49/49 insns, the gate
       is branch-target lenient) but branched the LAST range test into the 4th
       arm's OWN `lw c` -- ours 10400005 vs retail 10400006 -- i.e. the
       out-of-range path fell into the 4th quadrant's result load instead of
       going straight to the shared epilogue.  The four quadrants are
       exhaustive after `a %= 0x1000` on a non-negative `a`, so the retail
       source simply FALLS OFF THE END (no final return; $v0 is left holding
       the last sltiu result, 0).  FALSIFIED on the way: `return 0;` and
       `int inLast = (...); if (!inLast) return inLast;` -- both make gcc build
       a separate `move v0,zero` block (+2/+3 insns, count mismatch); cse's
       record_jump_equiv does NOT hand the sltiu 0 back to a written return.
       Now 43/49 words byte-identical, the other 6 are %hi/%lo + jal relocs. */
}

// cc: GCC 2.7.
extern int csin(int a)
{
    int s, c;

    if (a < 0) {
        int r;
        a = -a;
        a = a % 0x1000;
        if ((unsigned)a < 0x400)                { csincos(a, &s, &c);          r = s;  }
        else if ((unsigned)(a - 0x400) < 0x400) { csincos(0x7ff - a, &s, &c);  r = s;  }
        else if ((unsigned)(a - 0x800) < 0x400) { csincos(a - 0x800, &s, &c);  r = -s; }
        else if ((unsigned)(a - 0xc00) < 0x400) { csincos(0xfff - a, &s, &c);  r = -s; }
        return -r;
    }
    {
        int r;
        a = a % 0x1000;
        if ((unsigned)a < 0x400)                { csincos(a, &s, &c);          r = s;  }
        else if ((unsigned)(a - 0x400) < 0x400) { csincos(0x7ff - a, &s, &c);  r = s;  }
        else if ((unsigned)(a - 0x800) < 0x400) { csincos(a - 0x800, &s, &c);  r = -s; }
        else if ((unsigned)(a - 0xc00) < 0x400) { csincos(0xfff - a, &s, &c);  r = -s; }
        return r;
    }
}

// cc: GCC 2.7.
extern int csin_1(int a)
{
    int s, c;

    if ((unsigned)a < 0x400)                { csincos(a, &s, &c);          return s;  }
    else if ((unsigned)(a - 0x400) < 0x400) { csincos(0x7ff - a, &s, &c);  return s;  }
    else if ((unsigned)(a - 0x800) < 0x400) { csincos(a - 0x800, &s, &c);  return -s; }
    else if ((unsigned)(a - 0xc00) < 0x400) { csincos(0xfff - a, &s, &c);  return -s; }
}

// cc: GCC 2.7.
extern int csincos(int angle, int *psin, int *pcos)
{
    int buf[24];
    int i = 0;
    int *zo = buf + 17;            /* &z[i+1] */
    int *t = H_cor_tbl;            /* &tbl[i] */
    int *yo = buf + 9;             /* &y[i+1] */
    int *xi = buf;                 /* &x[i] : reads x[i]=xi[0], y[i]=xi[8], z[i]=xi[16] */
    buf[0] = 0x9b7;
    buf[8] = 0;
    buf[16] = angle;
    for (; i < 6; i++) {
        if (xi[16] >= 0) {
            xi[1] = xi[0] - (xi[8] >> i);
            *yo   = xi[8] + (xi[0] >> i);
            *zo   = xi[16] - *t;
        } else {
            xi[1] = xi[0] + (xi[8] >> i);
            *yo   = xi[8] - (xi[0] >> i);
            *zo   = xi[16] + *t;
        }
        zo++; t++; yo++; xi++;
    }
    *pcos = buf[6]  - (buf[22] * buf[14] >> 0xc);   /* x[6] - (z[6]*y[6] >> 12) */
    *psin = buf[14] + (buf[22] * buf[6]  >> 0xc);   /* y[6] + (z[6]*x[6] >> 12) */
    return *psin;
}

// cc: gcc-2.7.2-psx
long csqrt(long a)
{
    int e;
    int n;
    long x;

    if (a == 0) {
        return 0;
    }
    n = 8 - Lzc(a);
    if (n >= 0) {
        e = n >> 1;
        x = a >> (e * 2);
    } else {
        e = (n >> 1) + 1;
        x = a << -(e * 2);
    }
    e -= 6;
    if (e >= 0) {
        return csqrt_1(x) << e;
    } else {
        return csqrt_1(x) >> -e;
    }
}

// cc: gcc-2.7.2-psx
long csqrt_1(long a)
{
    long x[8];
    long y[8];
    long yt;
    long xt;
    long x1;
    long x2;
    int i;

    x[1] = a + 0x5D50AD;
    y[1] = a - 0x5D50AD;
    for (i = 1; i < 7; i++) {
        if (i != 4) {
            if (y[i] >= 0) {
                x[i + 1] = x[i] - (y[i] >> i);
                y[i + 1] = y[i] - (x[i] >> i);
            } else {
                x[i + 1] = x[i] + (y[i] >> i);
                y[i + 1] = y[i] + (x[i] >> i);
            }
        } else if ((yt = y[4]) >= 0) {
            xt = x[4];
            x1 = xt - (yt >> 4);
            xt = yt - (xt >> 4);
            x[4] = x1;
            y[4] = xt;
            if (xt >= 0) {
                x[5] = x1 - (xt >> 4);
                y[5] = xt - (x1 >> 4);
            } else {
                x[5] = x1 + (xt >> 4);
                y[5] = xt + (x1 >> 4);
            }
        } else {
            xt = x[4];
            x2 = xt + (yt >> 4);
            xt = yt + (xt >> 4);
            x[4] = x2;
            y[4] = xt;
            if (xt >= 0) {
                x[5] = x2 - (xt >> 4);
                y[5] = xt - (x2 >> 4);
            } else {
                x[5] = x2 + (xt >> 4);
                y[5] = xt + (x2 >> 4);
            }
        }
    }
    return x[7];
}

// cc: GCC 2.7.
void *nfs4_GteArenaAlloc(u32 size,u32 align)
{
 volatile u32 *used=(volatile u32 *)0x80138A04;u32 base=*(volatile u32 *)0x80138A08,p;
 if(align==0)align=1;p=(base+*used+align-1)&~(align-1);
 if(p+size>0x8013BD20)return 0;*used=p+size-base;return(void *)p;
}

// cc: GCC 2.7.
u32 nfs4_GteArenaCapacity(void){return 0x8013BD20-*(volatile u32 *)0x80138A08;}

// cc: GCC 2.7.
void nfs4_GteArenaReset(void){*(volatile u32 *)0x80138A04=0;}

// cc: GCC 2.7.
int nfs4_GteEnterRace(void){int result=SyslibMod_EnterRace();nfs4_GteArenaReset();return result;}

// cc: GCC 2.7.
Nfs4CompactMatrix *nfs4_RotMatrixZ_compact(int angle,Nfs4CompactMatrix *matrix)
{
    int sine,cosine;
    int m00,m01,m02,m10,m11,m12;
    nfs4_gte_sincos12(angle,&sine,&cosine);
    m00=matrix->m[0][0];m01=matrix->m[0][1];m02=matrix->m[0][2];
    m10=matrix->m[1][0];m11=matrix->m[1][1];m12=matrix->m[1][2];
    matrix->m[0][0]=(s16)nfs4_gte_mixsub12(cosine,m00,sine,m10);
    matrix->m[0][1]=(s16)nfs4_gte_mixsub12(cosine,m01,sine,m11);
    matrix->m[0][2]=(s16)nfs4_gte_mixsub12(cosine,m02,sine,m12);
    matrix->m[1][0]=(s16)nfs4_gte_mixadd12(sine,m00,cosine,m10);
    matrix->m[1][1]=(s16)nfs4_gte_mixadd12(sine,m01,cosine,m11);
    matrix->m[1][2]=(s16)nfs4_gte_mixadd12(sine,m02,cosine,m12);
    return matrix;
}

// cc: GCC 2.7.
Nfs4CompactMatrix *nfs4_RotMatrix_compact(Nfs4CompactSVector *r,Nfs4CompactMatrix *m)
{
 int sx,cx,sy,cy,sz,cz,nsy;
 nfs4_gte_sincos12(r->vx,&sx,&cx);nfs4_gte_sincos12(r->vy,&sy,&cy);nfs4_gte_sincos12(r->vz,&sz,&cz);
 nsy=-sy;
 m->m[0][0]=(s16)nfs4_gte_mul12(cz,cy);
 m->m[0][1]=(s16)nfs4_gte_mulneg12(sz,cy);
 m->m[0][2]=(s16)sy;
 {int czsy=nfs4_gte_mul12(cz,nsy);int szsy=nfs4_gte_mul12(sz,nsy);
  m->m[1][0]=(s16)(nfs4_gte_mul12(sz,cx)-nfs4_gte_mul12(czsy,sx));
  m->m[1][1]=(s16)(nfs4_gte_mul12(cz,cx)+nfs4_gte_mul12(szsy,sx));
  m->m[2][0]=(s16)(nfs4_gte_mul12(sz,sx)+nfs4_gte_mul12(czsy,cx));
  m->m[2][1]=(s16)(nfs4_gte_mul12(cz,sx)-nfs4_gte_mul12(szsy,cx));}
 m->m[1][2]=(s16)nfs4_gte_mulneg12(cy,sx);
 m->m[2][2]=(s16)nfs4_gte_mul12(cy,cx);
 return m;
}

// cc: GCC 2.7.
static int nfs4_gte_mixadd12(int a,int b,int c,int d){return (int)((u32)a*(u32)b+(u32)c*(u32)d)>>12;}

// cc: GCC 2.7.
static int nfs4_gte_mixsub12(int a,int b,int c,int d){return (int)((u32)a*(u32)b-(u32)c*(u32)d)>>12;}

// cc: GCC 2.7.
static int nfs4_gte_mul12(int a,int b){return (int)((u32)a*(u32)b)>>12;}

// cc: GCC 2.7.
static int nfs4_gte_mulneg12(int a,int b){return (int)(0-(u32)a*(u32)b)>>12;}

// cc: GCC 2.7.
static int nfs4_gte_sin12(int angle)
{
    unsigned int a=(unsigned int)angle&4095;
    unsigned int quadrant=a>>10;
    unsigned int pos=a&1023;
    int value=nfs4_gte_sin_quarter[(quadrant&1)?1024-pos:pos];
    return (quadrant&2)?-value:value;
}

// cc: GCC 2.7.
void nfs4_gte_sincos12(int angle,int *sine,int *cosine)
{
    *sine=nfs4_gte_sin12(angle);
    *cosine=nfs4_gte_sin12(angle+1024);
}

// cc: GCC 2.6.3
u32 psyq_gte_apply_rotation_ir(SVECTOR* input, VECTOR* output, u32 return_value) {
    u32 saved_return = return_value;
    u32 result;
    PSYQ_GTE_APPLY_SHORT(input, output);
    __asm__("" : "=r"(result) : "0"(saved_return));
    return result;
}

// cc: GCC 2.6.3
s32 psyq_gte_csqrt_kernel(s32 value) {
    s32 x[8];
    s32 y[8];
    s32 shift;
    x[1] = value + 0x005d50ad;
    y[1] = value - 0x005d50ad;
    for (shift = 1; shift < 7; shift++) {
        if (shift != 4) {
            if (y[shift] >= 0) {
                x[shift + 1] = x[shift] - (y[shift] >> shift);
                y[shift + 1] = y[shift] - (x[shift] >> shift);
            } else {
                x[shift + 1] = x[shift] + (y[shift] >> shift);
                y[shift + 1] = y[shift] + (x[shift] >> shift);
            }
        } else {
            if (y[shift] >= 0) {
                s32 old_x = x[shift];
                s32 quarter;
                quarter = old_x >> 4;
                x[shift] -= y[shift] >> 4;
                y[shift] -= quarter;
                if (y[shift] >= 0) {
                    x[shift + 1] = x[shift] - (y[shift] >> 4);
                    y[shift + 1] = y[shift] - (x[shift] >> 4);
                } else {
                    old_x = y[shift];
                    x[shift + 1] = x[shift] + (old_x >> 4);
                    y[shift + 1] = y[shift] + (x[shift] >> 4);
                }
            } else {
                s32 old_x = x[shift];
                s32 quarter;
                quarter = old_x >> 4;
                x[shift] += y[shift] >> 4;
                y[shift] += quarter;
                if (y[shift] >= 0) {
                    x[shift + 1] = x[shift] - (y[shift] >> 4);
                    y[shift + 1] = y[shift] - (x[shift] >> 4);
                } else {
                    old_x = y[shift];
                    x[shift + 1] = x[shift] + (old_x >> 4);
                    y[shift + 1] = y[shift] + (x[shift] >> 4);
                }
            }
        }
    }
    return x[7];
}

// cc: GCC 2.6.3
void psyq_gte_normalize_register_vector(void) {
    register s32 x __asm__("$8");
    register s32 y __asm__("$9");
    register s32 z __asm__("$10");
    register s32 square_x __asm__("$11");
    register s32 square_y __asm__("$12");
    register s32 square_z __asm__("$13");
    register s32 sum __asm__("$2");
    s32 leading;
    register s32 mask __asm__("$1");
    register s32 exponent __asm__("$14");
    register s32 difference __asm__("$11");
    register s32 normalized __asm__("$12");
    register s32 factor __asm__("$13");
    register u32 table_base __asm__("$13");
    register s32 zero __asm__("$0");
    PSYQ_GTE_NORMALIZE_SQUARE(x, y, z, square_x, square_y, square_z);
    PSYQ_CPU_TRAP_ADD(square_x, square_x, square_y);
    PSYQ_CPU_TRAP_ADD(sum, square_x, square_z);
    PSYQ_GTE_LZCS(sum, leading);
    mask = -2;
    leading &= mask;
    PSYQ_CPU_SIGNED_CONSTANT(exponent, 31);
    PSYQ_CPU_TRAP_SUB(exponent, exponent, leading);
    PSYQ_CPU_TRAP_ADDI(difference, leading, -24);
    exponent >>= 1;
    if (difference >= 0) {
        normalized = sum << difference;
        if (zero == 0)
            goto normalized_ready;
    }
    difference = zero + 24;
    PSYQ_CPU_TRAP_SUB(difference, difference, leading);
    normalized = sum >> difference;
normalized_ready:
    PSYQ_CPU_TRAP_ADDI(normalized, normalized, -64);
    normalized <<= 1;
    PSYQ_GTE_TABLE_HIGH_PAIRED(table_base, g_psyq_gte_inv_sqrt_table);
    table_base += normalized;
    __asm__("" : "=r"(table_base) : "0"(table_base));
    factor = *(s16*)table_base; /* The paired LO16 relocation supplies the table offset at this load. */
    PSYQ_GTE_NORMALIZE_SCALE(x, y, z, factor);
    x >>= exponent;
    y >>= exponent;
    z >>= exponent;
    __asm__ volatile("" : : "r"(x), "r"(y), "r"(z)); /* Keep all result shifts before the empty return delay slot. */
}

// cc: cc1-psx-26
long ratan2(long dx, long dy) {
    long ret;
    bool flag0;
    bool flag1;
    int lookup;

    flag0 = false;
    flag1 = false;
    if (dy < 0) {
        flag0 = true;
        dy = -dy;
    }
    if (dx < 0) {
        flag1 = true;
        dx = -dx;
    }
    if ((dy == 0) && (dx == 0)) {
        return 0;
    }
    if (dx < dy) {
        if (dx & 0x7FE00000) {
            lookup = (dx / (dy >> 10));
        } else {
            lookup = ((dx << 10) / dy);
        }
        ret = ratan_tbl[lookup];
    } else {
        if (dy & 0x7FE00000) {
            lookup = (dy / (dx >> 10));
        } else {
            lookup = ((dy << 10) / dx);
        }
        ret = 0x400 - ratan_tbl[lookup];
    }
    if (flag0)
        ret = 0x800 - ret;
    if (flag1)
        ret = -ret;
    return ret;
}

// cc: cc1-psx-26
int rcos(int a) {
    if (a < 0) {
        a = -a;
    }
    a &= 0xFFF;

    if (a <= 0x800) {
        if (a <= 0x400) {
            return rsin_tbl[0x400 - a];
        } else {
            return -rsin_tbl[a - 0x400];
        }
    } else {
        if (a <= 0xC00) {
            return -rsin_tbl[0xC00 - a];
        } else {
            return rsin_tbl[a - 0xC00];
        }
    }
}

// cc: cc1-psx-26
int rsin(int a) {
    if (a < 0) {
        return -sin_1(-a & 0xFFF);
    } else {
        return sin_1(a & 0xFFF);
    }
}

// cc: unknown
s32 rsinCore(s32 angle) {
    if (angle < 0x801) {
        if (angle < 0x401) {
            return g_SinTable[angle];
        }

        return g_SinTable[0x800 - angle];
    }

    if (angle < 0xC01) {
        return -g_SinTableBias800[angle];
    }

    return -g_SinTable[0x1000 - angle];
}

// cc: unknown
int rsin_lookup(int a)
{
    if (a >= 0 && a < 0x400)
        return gte_sin_table[a];
    if (a >= 0x400 && a < 0x800)
        return gte_sin_table[0x7FF - a];
    if (a >= 0x800 && a < 0xC00)
        return -gte_sin_table[a - 0x800];
    if (a >= 0xC00 && a < 0x1000)
        return -gte_sin_table[0xFFF - a];
}

// cc: cc1-psx-26
int sin_1(int a) {
    if (a <= 0x800) {
        if (a <= 0x400) {
            return rsin_tbl[a];
        } else {
            return rsin_tbl[0x800 - a];
        }
    } else {
        if (a <= 0xC00) {
            return -rsin_tbl[a - 0x800];
        } else {
            return -rsin_tbl[0x1000 - a];
        }
    }
}
