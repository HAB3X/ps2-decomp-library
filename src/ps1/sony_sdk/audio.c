/* audio: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: gcc-2.7.2
static double SpuClockNow()
{
	Uint64 c = SDL_GetPerformanceCounter() - s_spuClockBase;
	return (double)c * SPU_CLOCK_RATE / (double)SDL_GetPerformanceFrequency();
}

// cc: gcc-2.7.2
static int SpuLogEnabled()
{
	static int s_log = -1;
	if (s_log < 0)
	{
		const char* e = getenv("D1_SPU_LOG");
		s_log = e && *e && *e != '0';
	}
	return s_log;
}
