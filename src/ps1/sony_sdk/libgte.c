/* libgte: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: GCC 2.6.3
VECTOR* ApplyMatrixLV(MATRIX* matrix, VECTOR* input, VECTOR* output) {
    MATRIX* rotation = matrix;
    VECTOR* vector = input;
    /* Fixed scratch registers preserve the decomposed vector transform. */
    register VECTOR* destination __asm__("$6") = output;
    register s32 x __asm__("$8");
    register s32 y __asm__("$9");
    register s32 z __asm__("$10");
    register s32 high_x __asm__("$11");
    register s32 high_y __asm__("$12");
    register s32 high_z __asm__("$13");
    register s32 zero __asm__("$0"); /* The hardware zero register preserves the retail relative joins. */
    PSYQ_GTE_LOAD_MATRIX(rotation, PSYQ_GTE_CTRL_R11_R12, PSYQ_GTE_CTRL_R13_R21, PSYQ_GTE_CTRL_R22_R23,
        PSYQ_GTE_CTRL_R31_R32, PSYQ_GTE_CTRL_R33);
    x = vector->vx;
    y = vector->vy;
    z = vector->vz;
    if (x < 0) {
        x = -x;
        high_x = x >> 15;
        x &= 0x7fff;
        high_x = -high_x;
        x = -x;
        if (zero == 0)
            goto x_ready;
    }
    high_x = x >> 15;
    x &= 0x7fff;
x_ready:
    if (y < 0) {
        y = -y;
        high_y = y >> 15;
        y &= 0x7fff;
        high_y = -high_y;
        y = -y;
        if (zero == 0)
            goto y_ready;
    }
    high_y = y >> 15;
    y &= 0x7fff;
y_ready:
    if (z < 0) {
        z = -z;
        high_z = z >> 15;
        z &= 0x7fff;
        high_z = -high_z;
        z = -z;
        if (zero == 0)
            goto z_ready;
    }
    high_z = z >> 15;
    z &= 0x7fff;
z_ready:
    PSYQ_GTE_APPLY_LONG_HIGH(high_x, high_y, high_z);
    PSYQ_GTE_APPLY_LONG_LOW(x, y, z);
    if (high_x < 0) {
        high_x = -high_x;
        high_x <<= 3;
        __asm__("" : "=r"(high_x) : "0"(high_x));
        high_x = -high_x;
        if (zero == 0)
            goto high_x_ready;
    }
    high_x <<= 3;
high_x_ready:
    if (high_y < 0) {
        high_y = -high_y;
        high_y <<= 3;
        __asm__("" : "=r"(high_y) : "0"(high_y));
        high_y = -high_y;
        if (zero == 0)
            goto high_y_ready;
    }
    high_y <<= 3;
high_y_ready:
    if (high_z < 0) {
        high_z = -high_z;
        high_z <<= 3;
        __asm__("" : "=r"(high_z) : "0"(high_z));
        high_z = -high_z;
        if (zero == 0)
            goto high_z_ready;
    }
    high_z <<= 3;
high_z_ready:
    PSYQ_GTE_READ_MAC(x, y, z);
    x += high_x;
    y += high_y;
    z += high_z;
    destination->vx = x;
    destination->vy = y;
    destination->vz = z;
    __asm__(""
        : "=r"(destination)
        : "0"(destination)
        : "memory"); /* Keep the retail return copy after all output stores. */
    return destination;
}

// cc: GCC 2.6.3
s32 AverageZ3(s32 z0, s32 z1, s32 z2) {
    s32 result;
    PSYQ_GTE_AVSZ3(z0, z1, z2, result);
    return result;
}

// cc: GCC 2.6.3
s32 AverageZ4(s32 z0, s32 z1, s32 z2, s32 z3) {
    s32 result;
    PSYQ_GTE_AVSZ4(z0, z1, z2, z3, result);
    return result;
}

// cc: GCC 2.6.3
MATRIX* CompMatrix(MATRIX* left, MATRIX* right, MATRIX* output) {
    /* Bindings preserve the handwritten destination and translation registers. */
    register MATRIX* destination __asm__("$6") = output;
    register s32 x __asm__("$8");
    register s32 y __asm__("$9");
    register s32 z __asm__("$10");
    register s32 left_x __asm__("$11");
    register s32 left_y __asm__("$12");
    register s32 left_z __asm__("$13");
    MATRIX* result;
    PSYQ_GTE_LOAD_MATRIX(left, PSYQ_GTE_CTRL_R11_R12, PSYQ_GTE_CTRL_R13_R21, PSYQ_GTE_CTRL_R22_R23,
        PSYQ_GTE_CTRL_R31_R32, PSYQ_GTE_CTRL_R33);
    PSYQ_GTE_MATRIX_COLUMNS(right);
    PSYQ_GTE_COMPOSE_STORE(destination, right);
    PSYQ_GTE_READ_MAC(x, y, z);
    left_x = left->t[0];
    left_y = left->t[1];
    left_z = left->t[2];
    PSYQ_CPU_TRAP_ADD(x, x, left_x);
    PSYQ_CPU_TRAP_ADD(y, y, left_y);
    PSYQ_CPU_TRAP_ADD(z, z, left_z);
    destination->t[0] = x;
    destination->t[1] = y;
    destination->t[2] = z;
    __asm__ volatile("" : "=r"(destination) : "0"(destination) : "memory");
    __asm__("" : "=r"(result) : "0"(destination));
    return result;
}

// cc: GCC 2.6.3
void DpqColor3(CVECTOR* c0, CVECTOR* c1, CVECTOR* c2, s32 depth, CVECTOR* out0, CVECTOR* out1, CVECTOR* out2) {
    PSYQ_GTE_DPCT(c0, c1, c2, depth, out0, out1, out2);
}

// cc: GCC 2.6.3
void DpqColorLight(VECTOR* input, CVECTOR* color, s32 depth, CVECTOR* output) {
    PSYQ_GTE_DCPL(input, color, depth, output);
}

// cc: GCC 2.6.3
void InitGeom(void) {
    s32 status;
    register s32 value __asm__(
        "$8"); /* Unpinned control constants use a saved register and create a nonretail frame. */
    PSYQ_CPU_GLOBAL_SAVE_RA(g_psyq_gte_init_saved_ra);
    PSYQ_CPU_GLOBAL_CALL(_patch_gte);
    PSYQ_CPU_GLOBAL_RESTORE_RA(g_psyq_gte_init_saved_ra);
    PSYQ_CPU_STATUS_READ(status);
    status |= PSYQ_GTE_COP2_ENABLE;
    PSYQ_CPU_STATUS_WRITE(status);
    PSYQ_CPU_SIGNED_CONSTANT(value, 341);
    PSYQ_GTE_CONTROL_WRITE_NOP(value, PSYQ_GTE_CTRL_ZSF3);
    PSYQ_CPU_SIGNED_CONSTANT(value, 256);
    PSYQ_GTE_CONTROL_WRITE_NOP(value, PSYQ_GTE_CTRL_ZSF4);
    PSYQ_CPU_SIGNED_CONSTANT(value, 1000);
    PSYQ_GTE_CONTROL_WRITE_NOP(value, PSYQ_GTE_CTRL_H);
    value = -4194;
    PSYQ_GTE_CONTROL_WRITE_NOP(value, PSYQ_GTE_CTRL_DQA);
    value = 0x01400000;
    PSYQ_GTE_CONTROL_WRITE_NOP(value, PSYQ_GTE_CTRL_DQB);
    PSYQ_GTE_ZERO_OFFSETS();
}

// cc: GCC 2.6.3
void Intpl(VECTOR* input, s32 depth, CVECTOR* output) {
    PSYQ_GTE_INTPLC(input, depth, output);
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

// cc: GCC 2.6.3
void LightColor(VECTOR* input, VECTOR* output) {
    PSYQ_GTE_IR_VECTOR(
        input, output, PSYQ_GTE_CMD_LIGHT_COLOR, PSYQ_GTE_DATA_IR1, PSYQ_GTE_DATA_IR2, PSYQ_GTE_DATA_IR3);
}

// cc: GCC 2.6.3
s32 Lzc(s32 value) {
    s32 count;
    PSYQ_GTE_LZCS(value, count);
    return count;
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

// cc: GCC 2.6.3
MATRIX* MulMatrix(MATRIX* left, MATRIX* right) {
    register MATRIX* left_operand __asm__("$4") = left; /* Retail directly uses argument registers. */
    register MATRIX* result __asm__("$2");
    PSYQ_GTE_LOAD_MATRIX(left_operand, PSYQ_GTE_CTRL_R11_R12, PSYQ_GTE_CTRL_R13_R21, PSYQ_GTE_CTRL_R22_R23,
        PSYQ_GTE_CTRL_R31_R32, PSYQ_GTE_CTRL_R33);
    PSYQ_GTE_MATRIX_COLUMNS(right);
    PSYQ_GTE_MATRIX_STORE(left_operand);
    result = left;
    __asm__ volatile("" : : "r"(result)); /* Keep the return copy before JR and its empty delay slot. */
    return result;
}

// cc: GCC 2.6.3
MATRIX* MulMatrix0(MATRIX* left, MATRIX* right, MATRIX* output) {
    /* The destination and exposed retail result remain in a2 and v0. */
    register MATRIX* destination __asm__("$6") = output;
    register MATRIX* result __asm__("$2");
    PSYQ_GTE_LOAD_MATRIX(left, PSYQ_GTE_CTRL_R11_R12, PSYQ_GTE_CTRL_R13_R21, PSYQ_GTE_CTRL_R22_R23,
        PSYQ_GTE_CTRL_R31_R32, PSYQ_GTE_CTRL_R33);
    PSYQ_GTE_MATRIX_COLUMNS(right);
    PSYQ_GTE_MATRIX_STORE(destination);
    result = output;
    __asm__ volatile("" : : "r"(result)); /* Keep the return copy before JR and its empty delay slot. */
    return result;
}

// cc: GCC 2.6.3
MATRIX* MulMatrix2(MATRIX* left, MATRIX* right) {
    register MATRIX* right_operand __asm__("$5") = right;
    register MATRIX* result __asm__("$2");
    PSYQ_GTE_LOAD_MATRIX(left, PSYQ_GTE_CTRL_R11_R12, PSYQ_GTE_CTRL_R13_R21, PSYQ_GTE_CTRL_R22_R23,
        PSYQ_GTE_CTRL_R31_R32, PSYQ_GTE_CTRL_R33);
    PSYQ_GTE_MATRIX_COLUMNS(right_operand);
    PSYQ_GTE_MATRIX_STORE(right_operand);
    result = right;
    __asm__ volatile("" : : "r"(result)); /* Keep the return copy before JR and its empty delay slot. */
    return result;
}

// cc: GCC 2.6.3
MATRIX* MulRotMatrix(MATRIX* matrix) {
    register MATRIX* input __asm__("$4") = matrix; /* Retail directly uses a0 until the result copy. */
    register MATRIX* result __asm__("$2");
    PSYQ_GTE_MATRIX_COLUMNS_WORD(input);
    PSYQ_GTE_MATRIX_STORE(input);
    result = matrix;
    __asm__ volatile("" : : "r"(result));
    return result;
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

// cc: GCC 2.6.3
void OuterProduct0(VECTOR* a, VECTOR* b, VECTOR* output) {
    PSYQ_GTE_OUTER_PRODUCT(a, b, output, PSYQ_GTE_CMD_OUTER_PRODUCT_0);
}

// cc: GCC 2.6.3
void OuterProduct12(VECTOR* a, VECTOR* b, VECTOR* output) {
    PSYQ_GTE_OUTER_PRODUCT(a, b, output, PSYQ_GTE_CMD_OUTER_PRODUCT_12);
}

// cc: GCC 2.6.3
void PopMatrix(void) {
    /* Fixed scratch registers reproduce the handwritten COP2/ABI allocation. */
    register s32 offset __asm__("$14");
    register MATRIX* frame __asm__("$15");
    register s32 first __asm__("$8");
    register s32 second __asm__("$9");
    register s32 third __asm__("$10");
    register u32 save_page __asm__("$1");
    offset = g_psyq_gte_matrix_stack_offset;
    if (offset > 0)
        goto restore_frame;
    save_page = PSYQ_GTE_MATRIX_STACK_RA_PAGE;
    PSYQ_GTE_GLOBAL_SAVE_RA_PAGE(save_page, g_psyq_gte_matrix_stack_saved_ra);
    PSYQ_GTE_GLOBAL_PRINTF(printf, g_psyq_gte_matrix_stack_underflow_message);
    PSYQ_CPU_GLOBAL_RESTORE_RA(g_psyq_gte_matrix_stack_saved_ra);
    goto* psyq_cpu_return_address;
restore_frame:
    PSYQ_CPU_TRAP_ADDI(offset, offset, -32);
    g_psyq_gte_matrix_stack_offset = offset;
    PSYQ_CPU_ADDRESS_HIGH(frame, g_psyq_gte_matrix_stack);
    frame = (MATRIX*)((u32)frame + offset);
    PSYQ_CPU_ADDRESS_LOW(frame, g_psyq_gte_matrix_stack);
    /* Rotation controls transfer 32-bit values; R33 includes MATRIX's 16-bit alignment field. */
    first = *(u32*)&frame->m[0][0];
    second = *(u32*)&frame->m[0][2];
    PSYQ_GTE_CTC2(PSYQ_GTE_CTRL_R11_R12, first);
    PSYQ_GTE_CTC2(PSYQ_GTE_CTRL_R13_R21, second);
    first = *(u32*)&frame->m[1][1];
    second = *(u32*)&frame->m[2][0];
    PSYQ_GTE_CTC2(PSYQ_GTE_CTRL_R22_R23, first);
    PSYQ_GTE_CTC2(PSYQ_GTE_CTRL_R31_R32, second);
    first = *(u32*)&frame->m[2][2];
    PSYQ_GTE_CONTROL_WRITE_NOP(first, PSYQ_GTE_CTRL_R33);
    first = frame->t[0];
    second = frame->t[1];
    third = frame->t[2];
    PSYQ_GTE_CTC2(PSYQ_GTE_CTRL_TRX, first);
    PSYQ_GTE_CTC2(PSYQ_GTE_CTRL_TRY, second);
    PSYQ_GTE_CTC2(PSYQ_GTE_CTRL_TRZ, third);
    goto* psyq_cpu_return_address;
}

// cc: GCC 2.6.3
void PushMatrix(void) {
    /* Fixed scratch registers reproduce the handwritten COP2/ABI allocation. */
    register s32 offset __asm__("$14");
    register MATRIX* frame __asm__("$15");
    register s32 first __asm__("$8");
    register s32 second __asm__("$9");
    register s32 third __asm__("$10");
    register u32 save_page __asm__("$1");
    register s32 available __asm__("$1");
    offset = g_psyq_gte_matrix_stack_offset;
    available = offset < 640;
    if (available)
        goto save_frame;
    save_page = PSYQ_GTE_MATRIX_STACK_RA_PAGE;
    PSYQ_GTE_GLOBAL_SAVE_RA_PAGE(save_page, g_psyq_gte_matrix_stack_saved_ra);
    PSYQ_GTE_GLOBAL_PRINTF(printf, g_psyq_gte_matrix_stack_overflow_message);
    PSYQ_CPU_GLOBAL_RESTORE_RA(g_psyq_gte_matrix_stack_saved_ra);
    goto* psyq_cpu_return_address;
save_frame:
    PSYQ_CPU_ADDRESS_HIGH(frame, g_psyq_gte_matrix_stack);
    frame = (MATRIX*)((u32)frame + offset);
    PSYQ_CPU_ADDRESS_LOW(frame, g_psyq_gte_matrix_stack);
    PSYQ_GTE_CFC2(PSYQ_GTE_CTRL_R11_R12, first);
    PSYQ_GTE_CFC2(PSYQ_GTE_CTRL_R13_R21, second);
    /* Rotation controls transfer 32-bit values; R33 includes MATRIX's 16-bit alignment field. */
    *(u32*)&frame->m[0][0] = first;
    *(u32*)&frame->m[0][2] = second;
    PSYQ_GTE_CFC2(PSYQ_GTE_CTRL_R22_R23, first);
    PSYQ_GTE_CFC2(PSYQ_GTE_CTRL_R31_R32, second);
    *(u32*)&frame->m[1][1] = first;
    *(u32*)&frame->m[2][0] = second;
    PSYQ_GTE_CFC2_NOP(PSYQ_GTE_CTRL_R33, first);
    *(u32*)&frame->m[2][2] = first;
    PSYQ_GTE_CFC2(PSYQ_GTE_CTRL_TRX, first);
    PSYQ_GTE_CFC2(PSYQ_GTE_CTRL_TRY, second);
    PSYQ_GTE_CFC2(PSYQ_GTE_CTRL_TRZ, third);
    frame->t[0] = first;
    frame->t[1] = second;
    frame->t[2] = third;
    PSYQ_CPU_TRAP_ADDI(offset, offset, 32);
    g_psyq_gte_matrix_stack_offset = offset;
    goto* psyq_cpu_return_address;
}

// cc: GCC 2.6.3
void ReadColorMatrix(MATRIX* output) {
    PSYQ_GTE_READ_MATRIX(output, PSYQ_GTE_CTRL_LR1_LR2, PSYQ_GTE_CTRL_LR3_LG1, PSYQ_GTE_CTRL_LG2_LG3,
        PSYQ_GTE_CTRL_LB1_LB2, PSYQ_GTE_CTRL_LB3, PSYQ_GTE_CTRL_RFC, PSYQ_GTE_CTRL_GFC, PSYQ_GTE_CTRL_BFC);
}

// cc: GCC 2.6.3
s32 ReadGeomScreen(void) {
    s32 screen;
    PSYQ_GTE_CFC2(PSYQ_GTE_CTRL_H, screen);
    return screen;
}

// cc: GCC 2.6.3
void ReadLightMatrix(MATRIX* output) {
    PSYQ_GTE_READ_MATRIX(output, PSYQ_GTE_CTRL_L11_L12, PSYQ_GTE_CTRL_L13_L21, PSYQ_GTE_CTRL_L22_L23,
        PSYQ_GTE_CTRL_L31_L32, PSYQ_GTE_CTRL_L33, PSYQ_GTE_CTRL_RBK, PSYQ_GTE_CTRL_GBK, PSYQ_GTE_CTRL_BBK);
}

// cc: GCC 2.6.3
void ReadRotMatrix(MATRIX* output) {
    PSYQ_GTE_READ_MATRIX(output, PSYQ_GTE_CTRL_R11_R12, PSYQ_GTE_CTRL_R13_R21, PSYQ_GTE_CTRL_R22_R23,
        PSYQ_GTE_CTRL_R31_R32, PSYQ_GTE_CTRL_R33, PSYQ_GTE_CTRL_TRX, PSYQ_GTE_CTRL_TRY, PSYQ_GTE_CTRL_TRZ);
}

// cc: GCC 2.6.3
MATRIX* RotMatrix(SVECTOR* rotation, MATRIX* output) {
    MATRIX* result;
    register s32 cosine_x __asm__("$8");
    register s32 cosine_y __asm__("$9");
    register s32 cosine_z __asm__("$10");
    register s32 sine_x __asm__("$11");
    register s32 negative_sine_y __asm__("$12");
    register s32 sine_z __asm__("$13");
    register s32 value __asm__("$14");
    register s32 angle __asm__("$15");
    register s32 temporary __asm__("$24");
    register s32 packed __asm__("$25");
    angle = rotation->vx;
    result = output;
    packed = angle & 0xfff;
    if (angle >= 0)
        goto positive_x;
    angle = 0U - angle;
    PSYQ_GTE_MASK_BRANCH_BEGIN(angle);
    angle &= 0xfff;
    PSYQ_GTE_MASK_BRANCH_END(angle);
    temporary = angle << 2;
    PSYQ_GTE_TABLE_HIGH_PAIRED(packed, g_psyq_gte_sin_cos_table);
    packed += temporary;
    __asm__(""
        : "=r"(packed)
        : "0"(packed)); /* Preserve packed 32-bit fetch/extraction; removing this contracts to LH. */
    packed = *(u32*)packed;
    temporary = packed << 16;
    temporary >>= 16;
    sine_x = 0U - temporary;
    cosine_x = packed >> 16;
    goto x_ready;
positive_x:
    temporary = packed << 2;
    PSYQ_GTE_TABLE_HIGH_PAIRED(packed, g_psyq_gte_sin_cos_table);
    packed += temporary;
    __asm__(""
        : "=r"(packed)
        : "0"(packed)); /* Preserve packed 32-bit fetch/extraction; removing this contracts to LH. */
    packed = *(u32*)packed;
    temporary = packed << 16;
    sine_x = temporary >> 16;
    cosine_x = packed >> 16;
    __asm__(""
        : "=r"(cosine_x)
        : "0"(cosine_x)); /* Keep the signed-angle arms separate; negative-arm cosine fills its jump delay. */
x_ready:
    angle = rotation->vy;
    packed = angle & 0xfff;
    if (angle >= 0)
        goto positive_y;
    angle = 0U - angle;
    PSYQ_GTE_MASK_BRANCH_BEGIN(angle);
    angle &= 0xfff;
    PSYQ_GTE_MASK_BRANCH_END(angle);
    temporary = angle << 2;
    PSYQ_GTE_TABLE_HIGH_PAIRED(packed, g_psyq_gte_sin_cos_table);
    packed += temporary;
    __asm__(""
        : "=r"(packed)
        : "0"(packed)); /* Preserve packed 32-bit fetch/extraction; removing this contracts to LH. */
    packed = *(u32*)packed;
    negative_sine_y = packed << 16;
    negative_sine_y >>= 16;
    value = 0U - negative_sine_y;
    cosine_y = packed >> 16;
    goto y_ready;
positive_y:
    temporary = packed << 2;
    PSYQ_GTE_TABLE_HIGH_PAIRED(packed, g_psyq_gte_sin_cos_table);
    packed += temporary;
    __asm__(""
        : "=r"(packed)
        : "0"(packed)); /* Preserve packed 32-bit fetch/extraction; removing this contracts to LH. */
    packed = *(u32*)packed;
    value = packed << 16;
    value >>= 16;
    negative_sine_y = 0U - value;
    cosine_y = packed >> 16;
    __asm__(""
        : "=r"(cosine_y)
        : "0"(cosine_y)); /* Keep the signed-angle arms separate; negative-arm cosine fills its jump delay. */
y_ready:
    PSYQ_GTE_MULTU_BEGIN(cosine_y, sine_x);
    angle = rotation->vz;
    output->m[0][2] = value;
    PSYQ_GTE_READ_LO(temporary);
    packed = 0U - temporary;
    value = packed >> 12;
    PSYQ_GTE_MULTU_BEGIN(cosine_y, cosine_x);
    output->m[1][2] = value;
    packed = angle & 0xfff;
    if (angle >= 0)
        goto positive_z;
    PSYQ_GTE_READ_LO(temporary);
    value = temporary >> 12;
    output->m[2][2] = value;
    __asm__ volatile(""
        : "=r"(angle)
        : "0"(angle)
        : "memory"); /* Finish the output store before negating the next angle. */
    angle = 0U - angle;
    PSYQ_GTE_MASK_BRANCH_BEGIN(angle);
    angle &= 0xfff;
    PSYQ_GTE_MASK_BRANCH_END(angle);
    temporary = angle << 2;
    PSYQ_GTE_TABLE_HIGH_PAIRED(packed, g_psyq_gte_sin_cos_table);
    packed += temporary;
    __asm__(""
        : "=r"(packed)
        : "0"(packed)); /* Preserve packed 32-bit fetch/extraction; removing this contracts to LH. */
    packed = *(u32*)packed;
    temporary = packed << 16;
    temporary >>= 16;
    sine_z = 0U - temporary;
    cosine_z = packed >> 16;
    goto z_ready;
positive_z:
    PSYQ_GTE_READ_LO(angle);
    value = angle >> 12;
    output->m[2][2] = value;
    __asm__ volatile("" : : : "memory"); /* Finish the store before the paired table relocation sequence. */
    temporary = packed << 2;
    PSYQ_GTE_TABLE_HIGH_PAIRED(packed, g_psyq_gte_sin_cos_table);
    packed += temporary;
    __asm__(""
        : "=r"(packed)
        : "0"(packed)); /* Preserve packed 32-bit fetch/extraction; removing this contracts to LH. */
    packed = *(u32*)packed;
    temporary = packed << 16;
    sine_z = temporary >> 16;
    cosine_z = packed >> 16;
    __asm__(""
        : "=r"(cosine_z)
        : "0"(cosine_z)); /* Keep the signed-angle arms separate; negative-arm cosine fills its jump delay. */
z_ready:
    PSYQ_GTE_MULTU_BEGIN(cosine_z, cosine_y);
    PSYQ_GTE_READ_LO_WAIT2(angle);
    value = angle >> 12;
    output->m[0][0] = value;
    PSYQ_GTE_MULTU_BEGIN(sine_z, cosine_y);
    PSYQ_GTE_READ_LO_WAIT2(angle);
    value = 0U - angle;
    angle = value >> 12;
    PSYQ_GTE_MULTU_BEGIN(cosine_z, negative_sine_y);
    output->m[0][1] = angle;
    PSYQ_GTE_MULTIPLY_WAIT();
    PSYQ_GTE_READ_LO(angle);
    temporary = angle >> 12;
    PSYQ_GTE_MULTIPLY_WAIT();
    PSYQ_GTE_MULTU_BEGIN(temporary, sine_x);
    PSYQ_GTE_READ_LO_WAIT2(angle);
    value = angle >> 12;
    PSYQ_GTE_MULTIPLY_WAIT();
    PSYQ_GTE_MULTU_BEGIN(sine_z, cosine_x);
    PSYQ_GTE_READ_LO_WAIT2(angle);
    packed = angle >> 12;
    angle = packed - value;
    PSYQ_GTE_MULTU_BEGIN(temporary, cosine_x);
    output->m[1][0] = angle;
    PSYQ_GTE_MULTIPLY_WAIT();
    PSYQ_GTE_READ_LO(value);
    angle = value >> 12;
    PSYQ_GTE_MULTIPLY_WAIT();
    PSYQ_GTE_MULTU_BEGIN(sine_z, sine_x);
    PSYQ_GTE_READ_LO_WAIT2(value);
    packed = value >> 12;
    value = packed + angle;
    PSYQ_GTE_MULTU_BEGIN(sine_z, negative_sine_y);
    output->m[2][0] = value;
    PSYQ_GTE_MULTIPLY_WAIT();
    PSYQ_GTE_READ_LO(angle);
    temporary = angle >> 12;
    PSYQ_GTE_MULTIPLY_WAIT();
    PSYQ_GTE_MULTU_BEGIN(temporary, sine_x);
    PSYQ_GTE_READ_LO_WAIT2(angle);
    value = angle >> 12;
    PSYQ_GTE_MULTIPLY_WAIT();
    PSYQ_GTE_MULTU_BEGIN(cosine_z, cosine_x);
    PSYQ_GTE_READ_LO_WAIT2(angle);
    packed = angle >> 12;
    angle = packed + value;
    PSYQ_GTE_MULTU_BEGIN(temporary, cosine_x);
    output->m[1][1] = angle;
    PSYQ_GTE_MULTIPLY_WAIT();
    PSYQ_GTE_READ_LO(value);
    angle = value >> 12;
    PSYQ_GTE_MULTIPLY_WAIT();
    PSYQ_GTE_MULTU_BEGIN(cosine_z, sine_x);
    PSYQ_GTE_READ_LO_WAIT2(value);
    packed = value >> 12;
    value = packed - angle;
    output->m[2][1] = value;
    __asm__ volatile("" : : : "memory"); /* Keep the final empty return delay slot. */
    return result;
}

// cc: GCC 2.6.3
void RotTrans(SVECTOR* input, VECTOR* output, long* flag) {
    long result;
    PSYQ_GTE_ROTTRANS(input, output, result);
    *flag = result;
}

// cc: GCC 2.6.3
s32 RotTransPers(SVECTOR* input, s32* xy, s32* p, s32* flag) {
    s32 depth;
    PSYQ_GTE_ROTPERSP(input, xy, p, flag, depth);
    return depth >> 2;
}

// cc: GCC 2.6.3
s32 RotTransPers3(SVECTOR* v0, SVECTOR* v1, SVECTOR* v2, s32* xy0, s32* xy1, s32* xy2, s32* p, s32* flag) {
    s32 depth;
    PSYQ_GTE_ROTPERSP3(v0, v1, v2, xy0, xy1, xy2, p, flag, depth);
    return depth >> 2;
}

// cc: GCC 2.6.3
s32 RotTransPers4(
    SVECTOR* v0, SVECTOR* v1, SVECTOR* v2, SVECTOR* v3, s32* xy0, s32* xy1, s32* xy2, s32* xy3, s32* p, s32* flag) {
    register s32 first_flag __asm__("$3"); /* Retail carries the RTPT flag in v1 across RTPS. */
    s32 depth;
    PSYQ_GTE_ROTPERSP4_FIRST(v0, v1, v2, xy0, xy1, xy2, first_flag);
    PSYQ_GTE_ROTPERSP4_LAST(v3, xy3, p, flag, first_flag, depth);
    return depth >> 2;
}

// cc: GCC 2.6.3
void RotTransSV(SVECTOR* input, SVECTOR* output, s32* flag) {
    s32 result;
    PSYQ_GTE_ROTTRANSSV(input, output, result);
    *flag = result;
}

// cc: GCC 2.6.3
MATRIX* ScaleMatrix(MATRIX* matrix, VECTOR* scale) {
    /* Fixed scratch registers preserve the handwritten multiply/store sequence. */
    register u32 packed __asm__("$8");
    register s32 low __asm__("$9");
    register s32 high __asm__("$10");
    register u32 scale_x __asm__("$11");
    register u32 scale_y __asm__("$12");
    register u32 scale_z __asm__("$13");
    MATRIX* result;
    packed = *(u32*)&matrix->m[0][0];
    scale_x = scale->vx;
    low = packed & 0xffff;
    __asm__("" : "=r"(low) : "0"(low)); /* Keep the retail redundant low-half mask. */
    low = (low << 16) >> 16;
    PSYQ_GTE_MULTU_BEGIN(low, scale_x);
    scale_y = scale->vy;
    /* Keep the Y load before unpacking the high 16 bits. */
    __asm__ volatile("" : : "r"(scale_y));
    high = (s32)packed >> 16;
    scale_z = scale->vz;
    /* Both scale loads precede the next 32-bit matrix value. */
    __asm__ volatile("" : : "r"(scale_y), "r"(scale_z) : "memory");
    packed = *(u32*)&matrix->m[0][2];
    /* This 32-bit value loads before the result-pointer copy. */
    __asm__ volatile("" : "=r"(matrix) : "0"(matrix), "r"(packed) : "memory");
    __asm__("" : "=r"(result) : "0"(matrix)); /* Retail copies the result before the packed stores. */
    PSYQ_GTE_READ_LO(low);
    low = (low >> 12) & 0xffff;
    PSYQ_GTE_MULTU_BEGIN(high, scale_y);
    PSYQ_GTE_READ_LO(high);
    high = (high >> 12) << 16;
    low |= high;
    *(u32*)&matrix->m[0][0] = low;
    low = packed & 0xffff;
    __asm__("" : "=r"(low) : "0"(low));
    low = (low << 16) >> 16;
    PSYQ_GTE_MULTU_BEGIN(low, scale_z);
    high = (s32)packed >> 16;
    packed = *(u32*)&matrix->m[1][1];
    PSYQ_GTE_READ_LO(low);
    low = (low >> 12) & 0xffff;
    PSYQ_GTE_MULTU_BEGIN(high, scale_x);
    PSYQ_GTE_READ_LO(high);
    high = (high >> 12) << 16;
    low |= high;
    *(u32*)&matrix->m[0][2] = low;
    low = packed & 0xffff;
    __asm__("" : "=r"(low) : "0"(low));
    low = (low << 16) >> 16;
    PSYQ_GTE_MULTU_BEGIN(low, scale_y);
    high = (s32)packed >> 16;
    packed = *(u32*)&matrix->m[2][0];
    PSYQ_GTE_READ_LO(low);
    low = (low >> 12) & 0xffff;
    PSYQ_GTE_MULTU_BEGIN(high, scale_z);
    PSYQ_GTE_READ_LO(high);
    high = (high >> 12) << 16;
    low |= high;
    *(u32*)&matrix->m[1][1] = low;
    low = packed & 0xffff;
    __asm__("" : "=r"(low) : "0"(low));
    low = (low << 16) >> 16;
    PSYQ_GTE_MULTU_BEGIN(low, scale_x);
    high = (s32)packed >> 16;
    packed = *(u32*)&matrix->m[2][2];
    PSYQ_GTE_READ_LO(low);
    low = (low >> 12) & 0xffff;
    PSYQ_GTE_MULTU_BEGIN(high, scale_y);
    PSYQ_GTE_READ_LO(high);
    high = (high >> 12) << 16;
    low |= high;
    *(u32*)&matrix->m[2][0] = low;
    low = packed & 0xffff;
    __asm__("" : "=r"(low) : "0"(low));
    low = (low << 16) >> 16;
    PSYQ_GTE_MULTU_BEGIN(low, scale_z);
    PSYQ_GTE_READ_LO(low);
    low >>= 12;
    *(u32*)&matrix->m[2][2] = low;
    return result;
}

// cc: GCC 2.6.3
MATRIX* ScaleMatrixL(MATRIX* matrix, VECTOR* scale) {
    /* Fixed scratch registers preserve the handwritten multiply/store sequence. */
    register u32 packed __asm__("$8");
    register s32 low __asm__("$9");
    register s32 high __asm__("$10");
    register u32 scale_x __asm__("$11");
    register u32 scale_y __asm__("$12");
    register u32 scale_z __asm__("$13");
    MATRIX* result;
    packed = *(u32*)&matrix->m[0][0];
    scale_x = scale->vx;
    low = packed & 0xffff;
    __asm__("" : "=r"(low) : "0"(low)); /* Keep the retail redundant low-half mask. */
    low = (low << 16) >> 16;
    PSYQ_GTE_MULTU_BEGIN(low, scale_x);
    high = (s32)packed >> 16;
    scale_y = scale->vy;
    scale_z = scale->vz;
    /* Both scale loads precede the next 32-bit matrix value. */
    __asm__ volatile("" : : "r"(scale_y), "r"(scale_z) : "memory");
    packed = *(u32*)&matrix->m[0][2];
    /* This 32-bit value loads before the result-pointer copy. */
    __asm__ volatile("" : "=r"(matrix) : "0"(matrix), "r"(packed) : "memory");
    __asm__("" : "=r"(result) : "0"(matrix)); /* Retail copies the result before the packed stores. */
    PSYQ_GTE_READ_LO(low);
    low = (low >> 12) & 0xffff;
    PSYQ_GTE_MULTU_BEGIN(high, scale_x);
    PSYQ_GTE_READ_LO(high);
    high = (high >> 12) << 16;
    low |= high;
    *(u32*)&matrix->m[0][0] = low;
    low = packed & 0xffff;
    __asm__("" : "=r"(low) : "0"(low));
    low = (low << 16) >> 16;
    PSYQ_GTE_MULTU_BEGIN(low, scale_x);
    high = (s32)packed >> 16;
    packed = *(u32*)&matrix->m[1][1];
    PSYQ_GTE_READ_LO(low);
    low = (low >> 12) & 0xffff;
    PSYQ_GTE_MULTU_BEGIN(high, scale_y);
    PSYQ_GTE_READ_LO(high);
    high = (high >> 12) << 16;
    low |= high;
    *(u32*)&matrix->m[0][2] = low;
    low = packed & 0xffff;
    __asm__("" : "=r"(low) : "0"(low));
    low = (low << 16) >> 16;
    PSYQ_GTE_MULTU_BEGIN(low, scale_y);
    high = (s32)packed >> 16;
    packed = *(u32*)&matrix->m[2][0];
    PSYQ_GTE_READ_LO(low);
    low = (low >> 12) & 0xffff;
    PSYQ_GTE_MULTU_BEGIN(high, scale_y);
    PSYQ_GTE_READ_LO(high);
    high = (high >> 12) << 16;
    low |= high;
    *(u32*)&matrix->m[1][1] = low;
    low = packed & 0xffff;
    __asm__("" : "=r"(low) : "0"(low));
    low = (low << 16) >> 16;
    PSYQ_GTE_MULTU_BEGIN(low, scale_z);
    high = (s32)packed >> 16;
    packed = *(u32*)&matrix->m[2][2];
    PSYQ_GTE_READ_LO(low);
    low = (low >> 12) & 0xffff;
    PSYQ_GTE_MULTU_BEGIN(high, scale_z);
    PSYQ_GTE_READ_LO(high);
    high = (high >> 12) << 16;
    low |= high;
    *(u32*)&matrix->m[2][0] = low;
    low = packed & 0xffff;
    __asm__("" : "=r"(low) : "0"(low));
    low = (low << 16) >> 16;
    PSYQ_GTE_MULTU_BEGIN(low, scale_z);
    PSYQ_GTE_READ_LO(low);
    low >>= 12;
    *(u32*)&matrix->m[2][2] = low;
    return result;
}

// cc: GCC 2.6.3
void SetBackColor(s32 r, s32 g, s32 b) {
    r <<= 4;
    g <<= 4;
    b <<= 4;
    PSYQ_GTE_CTC2(PSYQ_GTE_CTRL_RBK, r);
    PSYQ_GTE_CTC2(PSYQ_GTE_CTRL_GBK, g);
    PSYQ_GTE_CTC2(PSYQ_GTE_CTRL_BBK, b);
}

// cc: GCC 2.6.3
void SetColorMatrix(MATRIX* matrix) {
    PSYQ_GTE_LOAD_MATRIX(matrix, PSYQ_GTE_CTRL_LR1_LR2, PSYQ_GTE_CTRL_LR3_LG1, PSYQ_GTE_CTRL_LG2_LG3,
        PSYQ_GTE_CTRL_LB1_LB2, PSYQ_GTE_CTRL_LB3);
}

// cc: GCC 2.6.3
void SetFarColor(s32 r, s32 g, s32 b) {
    r <<= 4;
    g <<= 4;
    b <<= 4;
    PSYQ_GTE_CTC2(PSYQ_GTE_CTRL_RFC, r);
    PSYQ_GTE_CTC2(PSYQ_GTE_CTRL_GFC, g);
    PSYQ_GTE_CTC2(PSYQ_GTE_CTRL_BFC, b);
}

// cc: GCC 2.6.3
void SetGeomOffset(int x, int y) {
    x <<= 16;
    y <<= 16;
    PSYQ_GTE_CTC2(PSYQ_GTE_CTRL_OFX, x);
    PSYQ_GTE_CTC2(PSYQ_GTE_CTRL_OFY, y);
}

// cc: GCC 2.6.3
void SetGeomScreen(int screen) {
    PSYQ_GTE_CTC2(PSYQ_GTE_CTRL_H, screen);
}

// cc: GCC 2.6.3
void SetLightMatrix(MATRIX* matrix) {
    PSYQ_GTE_LOAD_MATRIX(matrix, PSYQ_GTE_CTRL_L11_L12, PSYQ_GTE_CTRL_L13_L21, PSYQ_GTE_CTRL_L22_L23,
        PSYQ_GTE_CTRL_L31_L32, PSYQ_GTE_CTRL_L33);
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

// cc: GCC 2.6.3
void SetRotMatrix(MATRIX* matrix) {
    PSYQ_GTE_LOAD_MATRIX(matrix, PSYQ_GTE_CTRL_R11_R12, PSYQ_GTE_CTRL_R13_R21, PSYQ_GTE_CTRL_R22_R23,
        PSYQ_GTE_CTRL_R31_R32, PSYQ_GTE_CTRL_R33);
}

// cc: GCC 2.6.3
void SetTransMatrix(MATRIX* matrix) {
    PSYQ_GTE_LOAD_TRANSLATION(matrix);
}

// cc: GCC 2.6.3
VECTOR* Square0(VECTOR* input, VECTOR* output) {
    register VECTOR* destination __asm__("$5") = output; /* Retail uses a1 until the return delay slot. */
    PSYQ_GTE_IR_VECTOR(
        input, destination, PSYQ_GTE_CMD_SQUARE_0, PSYQ_GTE_DATA_MAC1, PSYQ_GTE_DATA_MAC2, PSYQ_GTE_DATA_MAC3);
    return output;
}

// cc: GCC 2.6.3
VECTOR* Square12(VECTOR* input, VECTOR* output) {
    register VECTOR* destination __asm__("$5") = output; /* Retail uses a1 until the return delay slot. */
    PSYQ_GTE_IR_VECTOR(
        input, destination, PSYQ_GTE_CMD_SQUARE_12, PSYQ_GTE_DATA_MAC1, PSYQ_GTE_DATA_MAC2, PSYQ_GTE_DATA_MAC3);
    return output;
}

// cc: GCC 2.6.3
long SquareRoot0(long value) {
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
    __asm__ volatile("" : : : "memory"); /* Keep the retail empty initial branch delay slot. */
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
    PSYQ_GTE_TABLE_HIGH_PAIRED(table_base, g_psyq_gte_sqrt_table);
    table_base += normalized;
    __asm__("" : "=r"(table_base) : "0"(table_base)); /* Keep the low-half table load as the relocation target. */
    factor = *(s16*)table_base;                       /* Retail splits this symbol relocation across LUI and LH. */
    factor = factor << exponent;
    psyq_cpu_return_value = (u32)factor / ONE;
    __asm__ volatile("" : : "r"(psyq_cpu_return_value));
    goto* psyq_cpu_return_address;
zero_result:
    PSYQ_CPU_RETURN_ZERO();
}

// cc: GCC 2.6.3
s32 SquareRoot12(s32 value) {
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
    __asm__ volatile("" : : : "memory"); /* Keep the retail empty initial branch delay slot. */
    odd = psyq_cpu_return_value & 1;
    even_leading = -2;
    even_leading = psyq_cpu_return_value & even_leading;
    __asm__(""
        : "=r"(odd), "=r"(even_leading)
        : "0"(odd), "1"(even_leading)); /* Retail retains the parity scratch operation. */
    PSYQ_CPU_SIGNED_CONSTANT(exponent, 19);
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
    PSYQ_GTE_TABLE_HIGH_PAIRED(table_base, g_psyq_gte_sqrt_table);
    table_base += normalized;
    __asm__("" : "=r"(table_base) : "0"(table_base)); /* Keep the low-half table load as the relocation target. */
    factor = *(s16*)table_base;                       /* Retail splits this symbol relocation across LUI and LH. */
    PSYQ_CPU_LOAD_WAIT();
    if (exponent < 0)
        goto negative_exponent;
    psyq_cpu_return_value = factor << exponent;
    __asm__ volatile("" : : "r"(psyq_cpu_return_value)); /* Retain the positive-result JR NOP. */
    goto* psyq_cpu_return_address;
negative_exponent:
    PSYQ_CPU_TRAP_SUB(exponent, zero, exponent);
    psyq_cpu_return_value = (u32)factor >> exponent;
    goto* psyq_cpu_return_address;
zero_result:
    PSYQ_CPU_RETURN_ZERO();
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

// cc: GCC 2.6.3
MATRIX* TransMatrix(MATRIX* matrix, VECTOR* vector) {
    /* The three 32-bit translation components retain the handwritten t0-t2 store order. */
    register s32 x __asm__("$8") = vector->vx; /* The library uses fixed scratch registers. */
    register s32 y __asm__("$9") = vector->vy;
    register s32 z __asm__("$10") = vector->vz;
    MATRIX* result;
    matrix->t[0] = x;
    matrix->t[1] = y;
    matrix->t[2] = z;
    __asm__ volatile("" : : : "memory");      /* Retail completes all stores before the return copy. */
    __asm__("" : "=r"(result) : "0"(matrix)); /* Keep the return copy after the stores. */
    return result;
}

// cc: GCC 2.6.3
long VectorNormal(VECTOR* input, VECTOR* output) {
    /* The private worker fixes t0-t2/v0 and saves RA in a3. */
    register s32 x __asm__("$8");
    register s32 y __asm__("$9");
    register s32 z __asm__("$10");
    s32 sum;
    register u32 saved_ra __asm__("$7");
    x = input->vx;
    y = input->vy;
    z = input->vz;
    PSYQ_GTE_SAVE_RA(saved_ra);
    PSYQ_GTE_NORMALIZE_CALL(psyq_gte_normalize_register_vector, x, y, z, sum);
    PSYQ_GTE_RESTORE_RA(saved_ra);
    output->vx = x;
    output->vy = y;
    output->vz = z;
    return sum;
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

// cc: GCC 2.6.3
long ratan2(long y, long x) {
    long negative_x = 0;
    long negative_y = 0;
    long result;
    if (x < 0) {
        negative_x = 1;
        x = -x;
    }
    if (y < 0) {
        negative_y = 1;
        y = -y;
    }
    if (!x && !y)
        return 0;
    if (y < x) {
        if (y & 0x7fe00000)
            y /= x >> 10;
        else
            y = (y << 10) / x;
        result = g_psyq_gte_atan_ratio_table[y];
    } else {
        if (x & 0x7fe00000)
            y = x / (y >> 10);
        else
            y = (x << 10) / y;
        result = ONE / 4 - g_psyq_gte_atan_ratio_table[y];
    }
    if (negative_x)
        result = ONE / 2 - result;
    if (negative_y)
        result = -result;
    return result;
}

// cc: GCC 2.6.3
s32 rcos(s32 angle) {
    s32 result;
    if (angle < 0)
        angle = -angle;
    angle &= (ONE - 1);
    if (angle <= (ONE / 2)) {
        if (angle <= (ONE / 4))
            result = g_psyq_gte_sine_quarter_table[(ONE / 4) - angle];
        else
            result = -g_psyq_gte_sine_quarter_table[angle - (ONE / 4)];
    } else {
        if (angle > (3 * ONE / 4))
            result = g_psyq_gte_sine_quarter_table[angle - (3 * ONE / 4)];
        else
            result = -g_psyq_gte_sine_quarter_table[(3 * ONE / 4) - angle];
    }
    return result;
}

// cc: GCC 2.6.3
s32 rsin(s32 angle) {
    s32 result;
    if (angle >= 0)
        result = sin_1(angle & (ONE - 1));
    else
        result = -sin_1(-angle & (ONE - 1));
    return result;
}

// cc: GCC 2.6.3
s32 sin_1(s32 angle) {
    s32 result;
    if (angle <= (ONE / 2)) {
        if (angle <= (ONE / 4))
            result = g_psyq_gte_sine_quarter_table[angle];
        else
            result = g_psyq_gte_sine_quarter_table[(ONE / 2) - angle];
    } else {
        if (angle > (3 * ONE / 4))
            result = -g_psyq_gte_sine_quarter_table[ONE - angle];
        else
            result = -g_psyq_gte_sine_quarter_table[angle - (ONE / 2)];
    }
    return result;
}
