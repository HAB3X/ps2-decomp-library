/* spu: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: ASPSX
s32 SpuReserveReverbWorkArea(s32 enabled) {
    s32 check_result;

    if (enabled != 0) {
        check_result = _SpuIsInAllocateArea_(spu_reverb_start_address);
        if (check_result == 0) {
            spu_reverb_range_override = 1;
            return 1;
        }
    }
    spu_reverb_range_override = 0;
    return 0;
}
