/* snd: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: aspsx
void SsPlayBack(short sep_no, short seq_no, short l_count) {
    _ss_score[sep_no][seq_no].unk90 &= ~0x200;
    _ss_score[sep_no][seq_no].unk90 &= ~0x4;
    _ss_score[sep_no][seq_no].unk90 |= 1;
    _ss_score[sep_no][seq_no].unk46 = l_count;
    _ss_score[sep_no][seq_no].unk48 = 0;
    _ss_score[sep_no][seq_no].read_pos = _ss_score[sep_no][seq_no].next_sep_pos;
    SpuVmSetSeqVol(sep_no, _ss_score[sep_no]->unk74, _ss_score[sep_no]->unk76, 0);
}

// cc: aspsx
static inline s32 _SsCheckDataEntry(s32 value) {
    switch (value) {
    case 0:
        return 0;
    case 10:
        return 0;
    default:
        return 0;
    }
}
