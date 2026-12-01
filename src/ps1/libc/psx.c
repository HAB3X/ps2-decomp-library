/* psx: PS1 libc functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: unknown
int psx_rand(void)
{
    rand_next = rand_next * 1103515245u + 12345u;
    return (int)((rand_next >> 16) & RAND_MAX_PSX);
}

// cc: unknown
void psx_srand(unsigned int seed)
{
    rand_next = seed;
}

// cc: ASPSX
int strcasecmp(const char* _l, const char* _r)
{
	const u_char* l = (u_char*)_l, * r = (u_char*)_r;
	for (; *l && *r && (*l == *r || tolower(*l) == tolower(*r)); l++, r++);
	return tolower(*l) - tolower(*r);
}
