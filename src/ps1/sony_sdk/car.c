/* car: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: MASPSX
void ScaleMatrixRow1(s32 scale, MatrixWords32 *matrix) {
    u32 factor = scale;

    matrix->fields.rotation00[1][0] = (s16)(matrix->fields.rotation00[1][0] * factor);
    matrix->fields.rotation00[1][1] = (s16)(matrix->fields.rotation00[1][1] * factor);
    matrix->fields.rotation00[1][2] = (s16)(matrix->fields.rotation00[1][2] * factor);
}
