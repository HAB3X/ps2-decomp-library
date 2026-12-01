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

// cc: PsyQ 4.0
VECTOR *ApplyRotMatrix(SVECTOR *v0, VECTOR *v1) {
    port_GteLoadData(PORT_GTE_VXY0, v0, 2);
    port_GteCommand(PORT_GTE_CMD_RTV0);
    port_GteStoreData(PORT_GTE_IR1, v1, 3);
    return v1;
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

// cc: maspsx
int AverageZ3(int z1, int z2, int z3) {
    int result;

    gte_ldsz3(z1, z2, z3);
    gte_avsz3();
    gte_getotz(result);
    return result;
}

// cc: maspsx
int AverageZ4(int z0, int z1, int z2, int z3) {
    int result;

    gte_ldsz4(z0, z1, z2, z3);
    gte_avsz4();
    gte_getotz(result);
    return result;
}

// cc: maspsx
void DpqColor3(void *rgb0, void *rgb1, void *rgb2, int interpolation,
               void * volatile out0, void * volatile out1,
               void * volatile out2) {
    gte_declare_three_outputs();

    gte_ldrgb0(rgb0);
    gte_ldrgb1(rgb1);
    gte_ldrgb2(rgb2);
    gte_ldrgb(rgb2);
    gte_ldir0(interpolation);
    gte_dpct_separate();
    gte_bind_three_outputs(out0, out1, out2);
    gte_strgb0_bound();
    gte_strgb1_bound();
    gte_strgb2_bound();
}

// cc: maspsx
void DpqColorLight(void *input, void *color, int depth, void *output) {
    gte_ldir123v(input);
    gte_ldrgb(color);
    gte_ldir0(depth);
    gte_dpcl();
    gte_strgb(output);
}

// cc: maspsx
void Intpl(void *input, int depth, void *output) {
    gte_ldir123v(input);
    gte_ldir0(depth);
    gte_intpl();
    gte_strgb(output);
}

// cc: GCC 2.6.3
void InvSquareRoot(long value, long* mantissa_out, long* exponent_out) {
    register s32 odd __asm__("$8");
    register s32 exponent __asm__("$9");
    register s32 even_leading __asm__("$10");
    register s32 difference __asm__("$11");
    register s32 normalized __asm__("$12");
    register s32 factor __asm__("$13");
    register s32 limit __asm__("$1");
    register u32 table_base __asm__("$13");
    register s32 zero __asm__("$0");
    PSYQ_GTE_LZCS(value, psyq_cpu_return_value);
    PSYQ_CPU_SIGNED_CONSTANT(limit, 32);
    if (psyq_cpu_return_value == limit)
        goto zero_result;
    if (psyq_cpu_return_value == 0)
        goto zero_result;
    __asm__ volatile("" : : : "memory");
    odd = psyq_cpu_return_value & 1;
    even_leading = -2;
    even_leading = psyq_cpu_return_value & even_leading;
    __asm__(""
        : "=r"(odd), "=r"(even_leading)
        : "0"(odd), "1"(even_leading)); /* Retail retains the parity scratch operation. */
    PSYQ_CPU_SIGNED_CONSTANT(exponent, 31);
    PSYQ_CPU_TRAP_SUB(exponent, exponent, even_leading);
    exponent >>= 1;
    PSYQ_CPU_TRAP_ADDI(difference, even_leading, -24);
    if (difference >= 0) {
        __asm__ volatile("" : : : "memory"); /* Preserve the empty BLTZ delay slot. */
        normalized = value << difference;
        PSYQ_CPU_SHARED_DELAY_BEGIN();
        if (zero == 0)
            goto normalized_ready;
    }
    difference = zero + 24;
    PSYQ_CPU_SHARED_DELAY_END();
    PSYQ_CPU_TRAP_SUB(difference, difference, even_leading);
    normalized = value >> difference;
normalized_ready:
    PSYQ_CPU_TRAP_ADDI(normalized, normalized, -64);
    normalized <<= 1;
    PSYQ_GTE_TABLE_HIGH_PAIRED(table_base, g_psyq_gte_inv_sqrt_table);
    table_base += normalized;
    __asm__("" : "=r"(table_base) : "0"(table_base)); /* Keep the low-half table load as the relocation target. */
    factor = *(s16*)table_base;                       /* Retail splits this symbol relocation across LUI and LH. */
    *exponent_out = exponent;
    *mantissa_out = factor;
    __asm__ volatile("" : : : "memory"); /* Finish both outputs before the return-code load; retain JR NOP. */
    PSYQ_CPU_SIGNED_CONSTANT(psyq_cpu_return_value, 1);
    goto* psyq_cpu_return_address;
zero_result:
    psyq_cpu_return_value = -1;
    goto* psyq_cpu_return_address;
}

// cc: maspsx
void LightColor(void *input, void *output) {
    gte_ldir123v(input);
    gte_lightcolor();
    gte_stir123(output);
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

// cc: maspsx
int Lzc(int value) {
    int result;

    gte_ldlzcs(value);
    gte_getlzcr(result);
    return result;
}

// cc: GCC 2.6.3
void MatrixNormal(MATRIX* input, MATRIX* output) {
    /* The GTE transport and private worker fix these scratch-register roles. */
    s32 x;
    s32 y;
    s32 z;
    register s32 second_x __asm__("$11");
    register s32 second_y __asm__("$12");
    register s32 second_z __asm__("$13");
    register s32 third_x __asm__("$15");
    register s32 third_y __asm__("$24");
    register s32 third_z __asm__("$25");
    s32 diagonal0;
    register s32 diagonal1 __asm__("$3");
    register s32 diagonal2 __asm__("$6");
    s32 sum;
    register u32 saved_ra __asm__("$7");
    x = input->m[0][0];
    y = input->m[0][1];
    z = input->m[0][2];
    second_x = input->m[1][0];
    second_y = input->m[1][1];
    second_z = input->m[1][2];
    PSYQ_GTE_READ_ROT_DIAGONAL(diagonal0, diagonal1, diagonal2);
    PSYQ_GTE_NORMAL_FIRST_CROSS(x, y, z, second_x, second_y, second_z, third_x, third_y, third_z);
    PSYQ_GTE_NORMAL_SECOND_CROSS(x, y, z, second_x, second_y, second_z);
    PSYQ_GTE_RESTORE_ROT_DIAGONAL(diagonal0, diagonal1, diagonal2);
    PSYQ_GTE_SAVE_RA(saved_ra);
    PSYQ_GTE_NORMALIZE_CALL(psyq_gte_normalize_register_vector, x, y, z, sum);
    output->m[0][0] = x;
    output->m[0][1] = y;
    output->m[0][2] = z;
    PSYQ_GTE_NORMAL_READ_SECOND(x, y, z);
    PSYQ_GTE_NORMALIZE_CALL(psyq_gte_normalize_register_vector, x, y, z, sum);
    output->m[1][0] = x;
    output->m[1][1] = y;
    output->m[1][2] = z;
    __asm__ volatile(""
        :
        :
        : "memory"); /* Complete second-row stores before the next scratch-register argument copies. */
    x = third_x;
    y = third_y;
    PSYQ_GTE_NORMALIZE_CALL_Z(psyq_gte_normalize_register_vector, x, y, z, sum, third_z);
    PSYQ_GTE_RESTORE_RA(saved_ra);
    output->m[2][0] = x;
    output->m[2][1] = y;
    output->m[2][2] = z;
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

// cc: GCC 2.6.3
MATRIX* MulRotMatrix0(MATRIX* matrix, MATRIX* output) {
    /* The destination and returned pointer retain the handwritten a1/v0 transport. */
    register MATRIX* destination __asm__("$5") = output;
    register MATRIX* result __asm__("$2");
    PSYQ_GTE_MATRIX_COLUMNS(matrix);
    PSYQ_GTE_MATRIX_STORE(destination);
    result = output;
    __asm__ volatile("" : : "r"(result));
    return result;
}

// cc: GCC 2.6.3
long NormalClip(long a, long b, long c) {
    long result;
    PSYQ_GTE_NORMALCLIP(a, b, c, result);
    return result;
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

// cc: maspsx
void OuterProduct0(void *matrix_column, void *vector, void *output) {
    gte_pushrotcol0();
    gte_ldopv1(matrix_column);
    gte_ldopv(vector);
    gte_op0();
    gte_stmac(output);
    gte_poprotcol0();
}

// cc: maspsx
void OuterProduct12(void *matrix_column, void *vector, void *output) {
    gte_pushrotcol0();
    gte_ldopv1(matrix_column);
    gte_ldopv(vector);
    gte_op12();
    gte_stmac(output);
    gte_poprotcol0();
}

// cc: PsyQ 4.0
static s32 Product(s32 a, s32 b) { return (s32)((u32)a * (u32)b) >> 12; }

// cc: GCC 2.6.3
void ReadColorMatrix(MATRIX* output) {
    PSYQ_GTE_READ_MATRIX(output, PSYQ_GTE_CTRL_LR1_LR2, PSYQ_GTE_CTRL_LR3_LG1, PSYQ_GTE_CTRL_LG2_LG3,
        PSYQ_GTE_CTRL_LB1_LB2, PSYQ_GTE_CTRL_LB3, PSYQ_GTE_CTRL_RFC, PSYQ_GTE_CTRL_GFC, PSYQ_GTE_CTRL_BFC);
}

// cc: PsyQ 4.0
s32 ReadGeomScreen(void) { return (s32)port_GteReadControl(PORT_GTE_PLANE); }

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

// cc: maspsx
GteMatrix *RotMatrixZ(s32 angle, GteMatrix *m) {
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
    register s32 y0 asm("$13");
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
        scratch = scratch >> 16;
        negative_sine = 0U - scratch;
        cosine = packed >> 16;
    } else {
        temp = packed << 2;
        packed = GTE_SINE_WORD_AT_OFFSET(temp);
        temp = packed << 16;
        asm volatile("" : "=r"(temp) : "0"(temp));
        negative_sine = temp >> 16;
        cosine = packed >> 16;
        asm volatile("" : "=r"(cosine) : "0"(cosine));
    }
    x0 = m->m[0][0];
    y0 = m->m[1][0];
    asm volatile("" : : "r"(x0), "r"(y0));
    product = GTE_MULTU(cosine, x0);
    x1 = m->m[0][1];
    asm volatile("" : : "r"(x1) : "memory");
    scratch = m->m[1][1];
    asm volatile("" : "=l"(low) : "x"(product));
    temp = low;
    asm volatile("" : "=r"(temp) : "0"(temp));
    x2 = m->m[0][2];
    asm volatile("" : : "r"(x2) : "memory");
    a = m->m[1][2];
    asm volatile("" : : "r"(temp), "r"(x2), "r"(a));
    product = GTE_MULTU(negative_sine, y0);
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
    product = GTE_MULTU(cosine, y0);
    PE1_NOP_DEP("x", product);
    PE1_NOP_DEP("x", product);
    asm volatile("" : "=l"(low) : "x"(product));
    packed = low;
    asm volatile("" : "=r"(temp), "=r"(packed) : "0"(temp), "1"(packed));
    packed = temp + packed;
    temp = packed >> 12;
    asm volatile("" : : "r"(temp));
    m->m[1][0] = temp;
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
    m->m[1][1] = temp;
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
    m->m[1][2] = temp;
    PE1_NOP();
    return ret;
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

// cc: gcc-2.5.7
void SetBackColor(s32 r, s32 g, s32 b)
{
    r <<= 4;
    g <<= 4;
    b <<= 4;
    gte_ctc2(r, 21);
    gte_ctc2(g, 22);
    gte_ctc2(b, 23);
}

// cc: gcc-2.5.7
void SetColorMatrix(void *m)
{
    gte_ldcolormatrix(m);
}

// cc: maspsx
void SetDQA(int dqa) {
    gte_lddqa(dqa);
}

// cc: maspsx
void SetDQB(int dqb) {
    gte_lddqb(dqb);
}

// cc: maspsx
void SetData32(int data) {
    gte_ldlzcs(data);
}

// cc: maspsx
void SetFarColor(int r, int g, int b) {
    r <<= 4;
    g <<= 4;
    b <<= 4;
    asm volatile("ctc2 %0,$21" : : "r"(r));
    asm volatile("ctc2 %0,$22" : : "r"(g));
    asm volatile("ctc2 %0,$23" : : "r"(b));
}

// cc: cc1-psx-26
void SetFogNear(long a, long h) {
    SetDQA(-(a * 0x140) / h);
    SetDQB(0x01400000);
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

// cc: gcc-2.5.7
void SetGeomOffset(s32 ofx, s32 ofy)
{
    ofx <<= 16;
    ofy <<= 16;
    gte_ctc2(ofx, 24);
    gte_ctc2(ofy, 25);
}

// cc: gcc-2.5.7
void SetGeomScreen(s32 h)
{
    gte_ctc2(h, 26);
}

// cc: maspsx
void SetIR0(int ir0) {
    gte_ldir0(ir0);
}

// cc: maspsx
void SetIR123(int ir1, int ir2, int ir3) {
    gte_ldir123(ir1, ir2, ir3);
}

// cc: gcc-2.5.7
void SetLightMatrix(void *m)
{
    gte_ldlightmatrix(m);
}

// cc: maspsx
void SetMAC123(int mac1, int mac2, int mac3) {
    gte_ldmac123(mac1, mac2, mac3);
}

// cc: GCC 2.6.3
MATRIX* SetMulMatrix(MATRIX* left, MATRIX* right) {
    register MATRIX* left_operand __asm__("$4") = left; /* Retail directly uses argument registers. */
    register MATRIX* result __asm__("$2");
    PSYQ_GTE_LOAD_MATRIX(left_operand, PSYQ_GTE_CTRL_R11_R12, PSYQ_GTE_CTRL_R13_R21, PSYQ_GTE_CTRL_R22_R23,
        PSYQ_GTE_CTRL_R31_R32, PSYQ_GTE_CTRL_R33);
    PSYQ_GTE_MATRIX_COLUMNS(right);
    PSYQ_GTE_MATRIX_TO_CONTROL();
    result = left;
    __asm__ volatile("" : : "r"(result));
    return result;
}

// cc: maspsx
void SetRGBfifo(void *c0, void *c1, void *c2) {
    gte_ldrgb0(c0);
    gte_ldrgb1(c1);
    gte_ldrgb2(c2);
}

// cc: maspsx
void SetRii(int r11r12, int r22r23, int r33) {
    gte_setrotcol0(r11r12, r22r23, r33);
}

// cc: maspsx
void SetSXSYfifo(int sxy0, int sxy1, int sxy2) {
    gte_ldsxy0(sxy0);
    gte_ldsxy1(sxy1);
    gte_ldsxy2(sxy2);
}

// cc: maspsx
void SetSZfifo3(int sz1, int sz2, int sz3) {
    gte_ldsz3(sz1, sz2, sz3);
}

// cc: maspsx
void SetSZfifo4(int sz0, int sz1, int sz2, int sz3) {
    gte_ldsz4(sz0, sz1, sz2, sz3);
}

// cc: maspsx
void SetVertex0(void *v) {
    gte_ldv0(v);
}

// cc: maspsx
void SetVertex1(void *v) {
    gte_ldv1(v);
}

// cc: maspsx
void SetVertex2(void *v) {
    gte_ldv2(v);
}

// cc: maspsx
void SetVertexTri(void *v0, void *v1, void *v2) {
    gte_ldv0(v0);
    gte_ldv1(v1);
    gte_ldv2(v2);
}

// cc: PsyQ 4.0
static void SineAndCosine(s32 angle, s32 *sine, s32 *cosine) {
    s32 index = (angle < 0) ? (s32)(0U - (u32)angle) & 0xFFF : angle & 0xFFF;

    *sine = (angle < 0) ? -rcossin_tbl[2 * index] : rcossin_tbl[2 * index];
    *cosine = rcossin_tbl[2 * index + 1];
}

// cc: maspsx
void *Square0(void *input, void *output) {
    gte_ldir123v(input);
    gte_sqr();
    gte_stmac_return(output);
    return output;
}

// cc: maspsx
void *Square12(void *input, void *output) {
    gte_ldir123v(input);
    gte_sqr12();
    gte_stmac_return(output);
    return output;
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

// cc: PsyQ 4.0
s32 SquareRoot12(s32 a) {
    s32 shift;
    const s16 *entry = RootEntry(a, &shift);

    if (!entry) {
        return 0;
    }
    shift = (19 - shift) >> 1;
    return (shift >= 0) ? *entry << shift : (s32)((u32)*entry >> -shift);
}

// cc: GCC 2.6.3
VECTOR* SquareSL0(SVECTOR* input, VECTOR* output) {
    PSYQ_GTE_SVECTOR_SQUARE_LONG(input, output, PSYQ_GTE_CMD_SQUARE_0);
    return output;
}

// cc: GCC 2.6.3
VECTOR* SquareSL12(SVECTOR* input, VECTOR* output) {
    PSYQ_GTE_SVECTOR_SQUARE_LONG(input, output, PSYQ_GTE_CMD_SQUARE_12);
    return output;
}

// cc: GCC 2.6.3
SVECTOR* SquareSS0(SVECTOR* input, SVECTOR* output) {
    PSYQ_GTE_SVECTOR_SQUARE(input, output, PSYQ_GTE_CMD_SQUARE_0);
    return output;
}

// cc: GCC 2.6.3
SVECTOR* SquareSS12(SVECTOR* input, SVECTOR* output) {
    PSYQ_GTE_SVECTOR_SQUARE(input, output, PSYQ_GTE_CMD_SQUARE_12);
    return output;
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

// cc: GCC 2.6.3
long VectorNormalS(VECTOR* input, SVECTOR* output) {
    /* The continuation receives wide components in the private t0-t2 ABI. */
    register s32 x __asm__("$8");
    register s32 y __asm__("$9");
    register s32 z __asm__("$10");
    x = input->vx;
    y = input->vy;
    z = input->vz;
    PSYQ_GTE_NORMAL_SHORT_TAIL(VectorNormalSS, output, x, y, z);
}

// cc: GCC 2.6.3
long VectorNormalSS(SVECTOR* input, SVECTOR* output) {
    /* The private worker fixes t0-t2/v0 and saves RA in a3. */
    register s32 x __asm__("$8");
    register s32 y __asm__("$9");
    register s32 z __asm__("$10");
    s32 sum;
    register u32 saved_ra __asm__("$7");
    x = input->vx;
    y = input->vy;
    z = input->vz;
    PSYQ_GTE_SAVE_RA_SHORT(saved_ra);
    PSYQ_GTE_NORMALIZE_CALL(psyq_gte_normalize_register_vector, x, y, z, sum);
    PSYQ_GTE_RESTORE_RA(saved_ra);
    output->vx = x;
    output->vy = y;
    output->vz = z;
    return sum;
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

// cc: GCC 2.6.3
void _patch_gte(void) {
    /* The copy loop retains the handwritten 32-bit value and template-bound registers. */
    psyq_bios_c0_table_t* table;
    u32* destination;
    register u32 word __asm__("$3");
    register u32* source __asm__("$10");
    register u32* end __asm__("$9");
    PSYQ_CPU_GLOBAL_SAVE_RA(g_psyq_gte_patch_saved_ra);
    PSYQ_CPU_GLOBAL_CALL(EnterCriticalSection);
    PSYQ_GTE_BIOS_TABLE(table);
    PSYQ_CPU_ADDRESS_HIGH(source, g_psyq_gte_exception_patch_template);
    PSYQ_CPU_ADDRESS_HIGH(end, g_psyq_gte_exception_patch_template_end);
    destination = table->exception_handler;
    PSYQ_CPU_ADDRESS_LOW(source, g_psyq_gte_exception_patch_template);
    PSYQ_CPU_ADDRESS_LOW(end, g_psyq_gte_exception_patch_template_end);
    do {
        word = *source++;
        destination++;
        destination[-1] = word;
    } while (source != end);
    PSYQ_CPU_GLOBAL_CALL(FlushCache);
    PSYQ_CPU_GLOBAL_CALL(ExitCriticalSection);
    PSYQ_CPU_GLOBAL_RESTORE_RA(g_psyq_gte_patch_saved_ra);
}

// cc: GCC 2.6.3
long csqrt(long value) {
    long result;
    long difference;
    long scale;
    long normalized;
    if (value == 0)
        result = 0;
    else {
        difference = 8 - Lzc(value);
        if (difference >= 0) {
            scale = difference >> 1;
            normalized = value >> (scale << 1);
        } else {
            scale = (difference >> 1) + 1;
            normalized = value << -(scale << 1);
        }
        scale -= 6;
        if (scale < 0)
            result = psyq_gte_csqrt_kernel(normalized) >> -scale;
        else
            result = psyq_gte_csqrt_kernel(normalized) << scale;
    }
    return result;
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
