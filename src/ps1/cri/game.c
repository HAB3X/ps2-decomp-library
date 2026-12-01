/* game: PS1 CRI functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: ASPSX
void sjis_append_number(char *buf, s32 num, s32 pad) {
    s32 digit;

    if (num >= 10000) {
        num = 9999;
    }
    digit = num / 1000;
    if (digit != 0) {
        strcat(buf, g_sjis_digit_strings[digit]);
    }
    digit = (num - digit * 1000) / 100;
    if (digit != 0) {
        strcat(buf, g_sjis_digit_strings[digit]);
    } else if (pad) {
        strcat(buf, g_sjis_space);
    }
    digit = (num % 100) / 10;
    if (digit != 0) {
        strcat(buf, g_sjis_digit_strings[digit]);
    } else if (pad) {
        strcat(buf, g_sjis_space);
    }
    digit = num % 10;
    strcat(buf, g_sjis_digit_strings[digit]);
}
