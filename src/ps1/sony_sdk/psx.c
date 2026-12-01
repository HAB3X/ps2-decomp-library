/* psx: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: gcc-2.7.2
u_long* BreakDraw(void)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: ASPSX
static int ClearTouchesDisplay(const RECT16* rect)
{
	const RECT16* d = &activeDispEnv.disp;
	return rect->x < d->x + d->w && d->x < rect->x + rect->w &&
		rect->y < d->y + d->h && d->y < rect->y + rect->h;
}

// cc: gcc-2.7.2
MATRIX* CompMatrixLV(MATRIX* m0, MATRIX* m1, MATRIX* m2)
{
	// UNTESTED
	// correct Psy-Q implementation
	VECTOR tmpHI;
	VECTOR tmpLO;

	gte_MulMatrix0(m0, m1, m2);

	// next... same as ApplyMatrixLV
	tmpHI.vx = m1->t[0];
	tmpHI.vy = m1->t[1];
	tmpHI.vz = m1->t[2];

	if (tmpHI.vx < 0)
	{
		tmpLO.vx = -(-tmpHI.vx >> 0xf);
		tmpHI.vx = -(-tmpHI.vx & 0x7fff);
	}
	else 
	{
		tmpLO.vx = tmpHI.vx >> 0xf;
		tmpHI.vx = tmpHI.vx & 0x7fff;
	}

	if (tmpHI.vy < 0)
	{
		tmpLO.vy = -(-tmpHI.vy >> 0xf);
		tmpHI.vy = -(-tmpHI.vy & 0x7fff);
	}
	else 
	{
		tmpLO.vy = tmpHI.vy >> 0xf;
		tmpHI.vy = tmpHI.vy & 0x7fff;
	}

	if (tmpHI.vz < 0)
	{
		tmpLO.vz = -(-tmpHI.vz >> 0xf);
		tmpHI.vz = -(-tmpHI.vz & 0x7fff);
	}
	else
	{
		tmpLO.vz = tmpHI.vz >> 0xf;
		tmpHI.vz = tmpHI.vz & 0x7fff;
	}

	gte_ldlvl(&tmpLO);
	gte_rtir_sf0();
	gte_stlvnl(&tmpLO);

	gte_ldlvl(&tmpHI);
	gte_rtir();

	if (tmpLO.vx < 0)
		tmpLO.vx = tmpLO.vx * 8;
	else
		tmpLO.vx = tmpLO.vx << 3;

	if (tmpLO.vy < 0)
		tmpLO.vy = tmpLO.vy * 8;
	else
		tmpLO.vy = tmpLO.vy << 3;

	if (tmpLO.vz < 0)
		tmpLO.vz = tmpLO.vz * 8;
	else
		tmpLO.vz = tmpLO.vz << 3;

	gte_stlvnl(&tmpHI);

	m2->t[0] = tmpHI.vx + tmpLO.vx + m0->t[0];
	m2->t[1] = tmpHI.vy + tmpLO.vy + m0->t[1];
	m2->t[2] = tmpHI.vz + tmpLO.vz + m0->t[2];

	return m2;
}

// cc: gcc-2.7.2
void Exception()
{
	PSYX_UNIMPLEMENTED();
}

// cc: gcc-2.7.2
int Exec(struct EXEC * unk00, int unk01, char** unk02)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: gcc-2.7.2
void GetConf(unsigned int* unk00, unsigned int* unk01, unsigned int* unk02)
{
	PSYX_UNIMPLEMENTED();
}

// cc: gcc-2.7.2
unsigned long GetCr()
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: gcc-2.7.2
int GetCurrentDirName(char* dest, char* src)
{
	char* str;

	str = dest;
	
	// start with folders
	strncpy(str, src, 16);
	
	while (*str)
	{
		if (*str == '\\')
		{
			*str = 0;
			break;
		}
		str++;
	}

	return str - dest;
}

// cc: gcc-2.7.2
unsigned long GetSp()
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: gcc-2.7.2
unsigned long GetSr()
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: gcc-2.7.2
unsigned long GetSysSp()
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: gcc-2.7.2
u_long* KanjiFntFlush(int id)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: gcc-2.7.2
int KanjiFntOpen(int x, int y, int w, int h, int dx, int dy, int cx, int cy, int isbg, int n)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: gcc-2.7.2
int Krom2RawAdd(unsigned int unk00)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: gcc-2.7.2
int Krom2RawAdd2(unsigned short unk00)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: gcc-2.7.2
int Load(char * unk00, struct EXEC* unk01)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: gcc-2.7.2
int LoadExec(char * unk00, unsigned int unk01, unsigned int unk02)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: gcc-2.7.2
int LoadTest(char*  unk00, struct EXEC* unk01)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: gcc-2.7.2
int OpenBinaryImageFile()
{
	// already open?
	// TODO: it has to be closed
	// FIXME: what if Psy-X users want to swap CDs?
	//if (g_UseCDImage)
	//	return 0;

	if (!g_imageFile.basePtr)
	{
		// open Binary
		g_imageFile.fp = fopen(g_cdImageBinaryFileName, "rb");

		if (!g_imageFile.fp)
		{
			eprinterr("CD image '%s' not found.\n", g_cdImageBinaryFileName);
			return 0;
		}
	}

	vfseek(&g_imageFile, 0, SEEK_END);
	unsigned int binFileLength = vftell(&g_imageFile);
	g_cdNumFrames = binFileLength / g_cdSectorSize;

	assert(g_cdNumFrames != 0);

	vfseek(&g_imageFile, 0, SEEK_SET);

	eprintinfo("Using '%s' image, sector size: %d, frames: %d\n", g_cdImageBinaryFileName, g_cdSectorSize, g_cdNumFrames);

	/*{
	 *
		Sector sector;
		fseek(g_imageFp, CD_ROOT_DIRECTORY_SECTOR * g_cdSectorSize, SEEK_SET);
		fread(&sector, sizeof(Sector), 1, g_imageFp);
		DumpFiles_r(&sector, "");
	}*/
	
	return 1;
}

// cc: gcc-2.7.2
void PadEnableGun(unsigned char unk00)
{
	PSYX_UNIMPLEMENTED();
}

// cc: gcc-2.7.2
void PadInitGun(unsigned char* unk00, int unk01)
{
	PSYX_UNIMPLEMENTED();
}

// cc: gcc-2.7.2
void PadInitMtap(unsigned char* slot1, unsigned char* slot2)
{
	PSYX_UNIMPLEMENTED();
	PsyX_Pad_InitPad(0, slot1);
	PsyX_Pad_InitPad(1, slot2);
}

// cc: gcc-2.7.2
void PadRemoveGun()
{
	PSYX_UNIMPLEMENTED();
}

// cc: gcc-2.7.2
int ParseCueSheet()
{
	if(g_imageFile.basePtr || strlen(g_cdImageBinaryFileName))
	{
		OpenBinaryImageFile();
		return 1;
	}
	
	int cdMode;
	char* binFileName = NULL;
	FILE* cueFp = fopen(DISC_CUE_FILENAME, "rb");

	if (cueFp == NULL)
	{
		eprinterr("%s not found.\n", DISC_CUE_FILENAME);
		return 0;
	}

	fseek(cueFp, 0, SEEK_END);

	unsigned int cueSheetFileLength = ftell(cueFp);
	char* cueSheet = (char*)malloc(cueSheetFileLength);
	
	fseek(cueFp, 0, SEEK_SET);
	fread(cueSheet, cueSheetFileLength, 1, cueFp);

	//Null terminated
	char* string = &cueSheet[0];
	if (!strncmp(string, "FILE", 4))
	{
		//Read the binary name since it's a file
		string += 5;
		if (isspace(string[0]))
		{
			string++;
		}

		//Get file name length
		char* afterFileName = string;
		char fileNameLength = 0;
		//While
		while (!isspace(afterFileName[0]))
		{
			afterFileName++;
			fileNameLength++;
		}

		if (string[0] == '"')
		{
			string[fileNameLength - 1] = 0;
			string++;
		}

		binFileName = string;
		string = afterFileName;

		if (isspace(string[0]))
			string++;

		/* Get Type of BIN file */
		assert(!strncmp(string, "BINARY", 6));
		string += 6;

		while (isspace(string[0]))
			string++;

		/* Get Track of BIN file */
		assert(!strncmp(string, "TRACK", 5));
		string += 5;

		while (isspace(string[0]))
			string++;

		g_cdCurrentTrack = atoi(string);

		string += 2;

		while (isspace(string[0]))
			string++;

		assert(!strncmp(string, "MODE", 4));
		string += 4;

		cdMode = atoi(string);
		string++;

		assert(string[0] == '/');
		string++;

		g_cdSectorSize = atoi(string);

		assert(g_cdSectorSize == CD_SECTOR_SIZE_MODE2);

		fclose(cueFp);

		// copy file name
		strcpy(g_cdImageBinaryFileName, binFileName);
		
		free(cueSheet);

		eprintinfo("CUE: '%s' is Mode %d image\n", g_cdImageBinaryFileName, cdMode);
		
		OpenBinaryImageFile();
	}

	return 1;
}

// cc: gcc-2.7.2
void PsyX_CDFS_Init(const char* imageFileName, int track /*= 0*/, int sectorSize /*= 0*/)
{
	g_UseCDImage = 1;

	strcpy(g_cdImageBinaryFileName, imageFileName);

	if (track > 0)
		g_cdCurrentTrack = track;
	
	if (sectorSize > 0)
		g_cdSectorSize = sectorSize;
}

// cc: gcc-2.7.2
void PsyX_CDFS_Init_Mem(const u_int* data, int size, int track /*= 0*/, int sectorSize /*= 0*/)
{
	g_UseCDImage = 1;

	strcpy(g_cdImageBinaryFileName, "_MEMORY");

	g_imageFile.fp = NULL;
	g_imageFile.basePtr = g_imageFile.curPtr = (u_char*)data;
	g_imageFile.size = size;

	if (track > 0)
		g_cdCurrentTrack = track;

	if (sectorSize > 0)
		g_cdSectorSize = sectorSize;
}

// cc: ASPSX
void PsyX_CDFS_SwapImage(const char* imageFileName)
{
	if (g_imageFile.fp)
		fclose(g_imageFile.fp);
	g_imageFile.fp = NULL;
	strcpy(g_cdImageBinaryFileName, imageFileName);
	OpenBinaryImageFile();
}

// cc: gcc-2.7.2
int PsyX_CD_CheckImageAvailable()
{
	if (g_UseCDImage)
	{
		if (!PsyX_IsCDImageInit())
			eprintwarn("WARNING - CD subsystem is not initialized yet!\n");
		else
			return 1;
	}

	return 0;
}

// cc: ASPSX
int PsyX_CD_GetImageInfo(const char** fileName, const u_char** mem, int* memSize, int* sectorSize)
{
	if (!g_UseCDImage)
		return 0;
	*fileName = g_imageFile.basePtr ? NULL : g_cdImageBinaryFileName;
	*mem = g_imageFile.basePtr;
	*memSize = (int)g_imageFile.size;
	*sectorSize = g_cdSectorSize;
	return 1;
}

// cc: gcc-2.7.2
int PsyX_IsCDImageInit()
{
	return g_imageFile.fp != NULL || g_imageFile.basePtr != NULL;
}

// cc: gcc-2.7.2
void ReturnFromException()
{
	PSYX_UNIMPLEMENTED();
}

// cc: gcc-2.7.2
MATRIX* RotMatrixZYX_gte(SVECTOR* r, MATRIX* m)
{
#if 0
	// TODO: correct Psy-Q implementation
#else
	m->m[0][0] = 0x1000;
	m->m[0][1] = 0;
	m->m[0][2] = 0;

	m->m[1][0] = 0;
	m->m[1][1] = 0x1000;
	m->m[1][2] = 0;

	m->m[2][0] = 0;
	m->m[2][1] = 0;
	m->m[2][2] = 0x1000;

	RotMatrixX(r->vx, m);
	RotMatrixY(r->vy, m);
	RotMatrixZ(r->vz, m);
#endif
	return m;
}

// cc: gcc-2.7.2
int SetConf(unsigned int unk00, unsigned int unk01, unsigned int unk02)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: gcc-2.7.2
void SetMem(int unk00)
{
	PSYX_UNIMPLEMENTED();
}

// cc: gcc-2.7.2
void SetPsyXDebugMarker(DR_PSYX_DBGMARKER* p, const char* str)
{
	setlen(p, sizeof(DR_PSYX_DBGMARKER) / 4 - P_LEN);
	p->code = 0xB2000000;
	p->text = str;
}

// cc: gcc-2.7.2
void SetPsyXTexture(DR_PSYX_TEX* p, uint grTextureId, int width, int height)
{
	setlen(p, 2);
	p->code[0] = 0xB1000000 | grTextureId;
	p->code[1] = width | (height << 16);
}

// cc: gcc-2.7.2
int SpuGetReverb(void)
{
	return PsyX_SPUAL_GetReverbState();
}

// cc: gcc-2.7.2
unsigned int SpuGetReverbVoice(void)
{
	return PsyX_SPUAL_GetReverbVoice();
}

// cc: gcc-2.7.2
void SpuGetVoicePitch(int vNum, unsigned short* pitch)
{
	PsyX_SPUAL_GetVoicePitch(vNum, pitch);
}

// cc: gcc-2.7.2
int SpuIsReverbWorkAreaReserved(int on_off)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: gcc-2.7.2
void SpuSetCommonCDReverb(int cd_reverb)
{
	PSYX_UNIMPLEMENTED();
}

// cc: gcc-2.7.2
void SpuSetKeyOnWithAttr(SpuVoiceAttr* attr)
{
	SpuSetVoiceAttr(attr);
	SpuSetKey(SPU_ON, attr->voice);
}

// cc: gcc-2.7.2
int SpuSetMute(int on_off)
{
	return PsyX_SPUAL_SetMute(on_off);
}

// cc: gcc-2.7.2
void SpuSetVoiceAR(int vNum, unsigned short AR)
{
	VOICE_ATTRIB_SETTER_SHORTCUT(SPU_VOICE_ADSR_AR, ar, AR);
}

// cc: gcc-2.7.2
extern void SpuSetVoiceDR(int vNum, unsigned short DR)
{
	VOICE_ATTRIB_SETTER_SHORTCUT(SPU_VOICE_ADSR_DR, dr, DR);
}

// cc: gcc-2.7.2
void SpuSetVoiceRR(int vNum, unsigned short RR)
{
	VOICE_ATTRIB_SETTER_SHORTCUT(SPU_VOICE_ADSR_RR, rr, RR);
}

// cc: gcc-2.7.2
extern void SpuSetVoiceSL(int vNum, unsigned short SL)
{
	VOICE_ATTRIB_SETTER_SHORTCUT(SPU_VOICE_ADSR_SL, sl, SL);
}

// cc: gcc-2.7.2
extern void SpuSetVoiceSR(int vNum, unsigned short SR)
{
	VOICE_ATTRIB_SETTER_SHORTCUT(SPU_VOICE_ADSR_SR, sr, SR);
}

// cc: gcc-2.7.2
void SystemError(char unk00, int unk01)
{
	PSYX_UNIMPLEMENTED();
}

// cc: gcc-2.7.2
void UnDeliverEvent(unsigned int ev1, int ev2)
{
	PSYX_UNIMPLEMENTED();
}

// cc: ASPSX
static int VSync_HCount(void)
{
	const Uint64 freq = SDL_GetPerformanceFrequency();
	const Uint64 now = SDL_GetPerformanceCounter();
	const Uint64 last = g_lain_lastVBlankTicks;
	const double lines = PsyX_Sys_VBlankRate() > 55.0 ? 262.5 : 312.5; // lines per field
	if (now <= last)
		return 0;
	return (int)((double)(now - last) / (double)freq * PsyX_Sys_VBlankRate() * lines) & 0xFFFF;
}

// cc: gcc-2.7.2
void _96_init(void)
{
	PSYX_UNIMPLEMENTED();
}

// cc: gcc-2.7.2
void _boot(void)
{
	PSYX_UNIMPLEMENTED();
}

// cc: gcc-2.7.2
unsigned int _card_chan(void)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: gcc-2.7.2
int _card_status(int drv)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: gcc-2.7.2
int _card_wait(int drv)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: gcc-2.7.2
void _eCdControlF_Pause()
{
	g_cdSpoolerSeekCmd = -1;
}

// cc: gcc-2.7.2
void _eCdControlF_ReadS(int sector)
{
#ifdef __EMSCRIPTEN__
	g_cdSpoolerSeekCmd = sector;

	if (g_cdReadDoneFlag)
	{
		while (g_emCDSpoolerRunning)
		{
			emscripten_sleep(0);
		}
	}

	//Print incoming data
	if (g_emCDSpoolerRunning == 0)
	{
		g_emCDSpoolerRunning = 1;
		eprintwarn("Running CD thread...\n");

		g_cdReadDoneFlag = 0;
		g_isCdSectorDataRead = 0;

		emscripten_set_timeout_loop(emCDSpoolerCallback, 1.0, NULL);
	}
#else
	if (!g_cdSpoolerMutex)
		g_cdSpoolerMutex = SDL_CreateMutex();

	CD_LOCK_MUTEX();
	g_cdSpoolerSeekCmd = sector;
	CD_UNLOCK_MUTEX();

	if (g_cdSpoolerPCThread && g_cdReadDoneFlag)
	{
		int returnValue;
		SDL_WaitThread(g_cdSpoolerPCThread, &returnValue);

		g_cdSpoolerPCThread = NULL;
	}

	if (!g_cdSpoolerPCThread)
	{
		g_cdSpoolerPCThread = SDL_CreateThread(_eCdSpoolerThreadFunc, "CDSpooler", NULL);

		if (NULL == g_cdSpoolerPCThread)
		{
			eprinterr("SDL_CreateThread failed: %s\n", SDL_GetError());
		}
	}
#endif // EMSCRIPTEN
}

// cc: gcc-2.7.2
CdlDataCB _eCdDataCallback(CdlDataCB cb)
{
	CdlDataCB old = g_dataCallback;
	CD_LOCK_MUTEX();
	g_dataCallback = cb;
	CD_UNLOCK_MUTEX();
	return old;
}

// cc: gcc-2.7.2
void _eCdGetSector(char* dest, int count)
{
	count *= 4;

	assert(count <= SECTOR_SIZE * 4);
	assert(dest);

	memcpy(dest, g_cdSectorData.data, count);
	g_isCdSectorDataRead = 1;
}

// cc: gcc-2.7.2
CdlCB _eCdReadyCallback(CdlCB cb)
{
	CdlCB old = g_readyCallback;
	
	CD_LOCK_MUTEX();
	g_readyCallback = cb;
	CD_UNLOCK_MUTEX();

	return old;
}

// cc: gcc-2.7.2
int _eCdSpoolerFunc()
{
	static u_char zero_bytes[] = { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 };

	CdlCB readyCb;
	CdlDataCB dataCb;

	CD_LOCK_MUTEX();

	if (g_cdSpoolerSeekCmd != 0)
	{
		int sector = g_cdSpoolerSeekCmd;

		if (sector == -1)
		{
			eprintinfo("CD: 'CdlPause'\n");

			g_cdSpoolerSeekCmd = 0;
			g_cdReadDoneFlag = 1;
		}
		else
		{
			eprintinfo("CD: 'CdlReadS' at %d\n", sector);

			// seek
			vfseek(&g_imageFile, sector * g_cdSectorSize, SEEK_SET);
			g_cdSpoolerSeekCmd = 0;
		}
	}

	dataCb = g_dataCallback;
	readyCb = g_readyCallback;

	CD_UNLOCK_MUTEX();

	// clear sector before proceed
	memset(&g_cdSectorData, 0, sizeof(g_cdSectorData));
	vfread(&g_cdSectorData, sizeof(Sector), 1, &g_imageFile);

	g_isCdSectorDataRead = 0;

	if (readyCb)
	{
		readyCb(1, zero_bytes);

		if (g_isCdSectorDataRead && dataCb)
			dataCb();
	}
	else
		return 0;

	return 1;
}

// cc: gcc-2.7.2
int _eCdSpoolerThreadFunc(void* data)
{
	//Print incoming data
	eprintwarn("Running CD thread...\n");

	g_cdReadDoneFlag = 0;
	g_isCdSectorDataRead = 0;

	do
	{
		if (_eCdSpoolerFunc() == 0)
			break;
	} while (!g_cdReadDoneFlag);

	eprintinfo("CD thread work done.\n");

	return 0;
}

// cc: gcc-2.7.2
int _get_errno(void)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: gcc-2.7.2
int _get_error(int unk00)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: unknown
static void abandon_building(void)
{
    if (building)
        free_frame(building);
    building = NULL;
}

// cc: unknown
static void asset_name(const char *iso, char *out, size_t size)
{
    while (*iso == '\\')
        iso++;
    size_t n = 0;
    for (; *iso && *iso != ';' && n + 1 < size; iso++)
        out[n++] = *iso == '\\' ? '/' : *iso;
    while (n > 0 && out[n - 1] == '.')
        n--;
    out[n] = '\0';
}

// cc: unknown
static int audio_track_at(int sector, bool *in_data)
{
    for (int t = track_count; t >= 2; t--) {
        if (sector >= track_start[t] - AUDIO_PREGAP) {
            *in_data = sector >= track_start[t] && sector < track_start[t] + track_sectors[t];
            return t;
        }
    }
    *in_data = false;
    return 0;
}

// cc: unknown
static int bcd(int v) { return (v / 10) << 4 | (v % 10); }

// cc: unknown
static void bits_fill(BitReader *br)
{
    while (br->count <= 16) {
        uint32_t half = (uint32_t)(br->data[0] | br->data[1] << 8);
        br->data += 2;
        br->bits |= half << (16 - br->count);
        br->count += 16;
    }
}

// cc: unknown
static unsigned bits_peek(BitReader *br, int n)
{
    bits_fill(br);
    return br->bits >> (32 - n);
}

// cc: unknown
static unsigned bits_read(BitReader *br, int n)
{
    unsigned v = bits_peek(br, n);
    br->bits <<= n;
    br->count -= n;
    return v;
}

// cc: unknown
static int block_at(Card *c, int first, int pos)
{
    int b = first;
    for (int skip = pos / BLOCK; skip > 0 && b != 0; skip--) {
        uint16_t next = (uint16_t)(frame(c, b)[8] | frame(c, b)[9] << 8);
        b = next == NO_NEXT ? 0 : next + 1;
    }
    return b;
}

// cc: unknown
static Card *card_of_chan(long chan)
{
    return (chan & 0x10) ? &cards[1] : &cards[0];
}

// cc: unknown
static Card *card_of_name(const char *name, const char **file)
{
    open_cards();
    if (strncmp(name, "bu", 2) != 0 || (name[2] != '0' && name[2] != '1') || name[3] != '0' || name[4] != ':')
        return NULL;
    Card *c = &cards[name[2] - '0'];
    if (!c->present || !formatted(c))
        return NULL;
    *file = name + 5;
    return c;
}

// cc: unknown
void card_set_image_paths(const char *slot1, const char *slot2)
{
    const char *paths[2] = {slot1, slot2};
    for (int s = 0; s < 2; s++) {
        cards[s].has_path = paths[s] != NULL;
        if (paths[s])
            snprintf(cards[s].path, sizeof(cards[s].path), "%s", paths[s]);
    }
    paths_given = 1;
    opened = 0;
}

// cc: gcc-2.7.2
int cd(char* unk00)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: unknown
void cd_audio_read(short *stereo, int frames)
{
    memset(stereo, 0, (size_t)frames * 2 * sizeof(short));
    if (streaming)
        stream_advance(frames);
    int done = 0;
    while (done < frames && audio_playing) {
        int sector = (int)(audio_frame / FRAMES_PER_SECTOR);
        if (sector >= disc_end) {
            audio_playing = false;
            break;
        }
        bool in_data;
        int track = audio_track_at(sector, &in_data);
        int offset = (int)(audio_frame % FRAMES_PER_SECTOR);
        int n = FRAMES_PER_SECTOR - offset;
        if (n > frames - done)
            n = frames - done;
        if (in_data && !audio_muted && open_track(track)) {
            u_char raw[FRAMES_PER_SECTOR * 4];
            long pos = WAV_HEADER + (long)(sector - track_start[track]) * RAW_SECTOR + offset * 4;
            fseek(track_file, pos, SEEK_SET);
            size_t got = fread(raw, 4, (size_t)n, track_file);
            for (size_t i = 0; i < got; i++) {
                int l = (short)(raw[i * 4] | raw[i * 4 + 1] << 8);
                int r = (short)(raw[i * 4 + 2] | raw[i * 4 + 3] << 8);
                short *out = &stereo[(done + (int)i) * 2];
                out[0] = saturate((l * mix.val0 + r * mix.val3) >> 7);
                out[1] = saturate((r * mix.val2 + l * mix.val1) >> 7);
            }
        }
        done += n;
        audio_frame += n;
        int next = (int)(audio_frame / FRAMES_PER_SECTOR);
        if (next != sector && next % REPORT_INTERVAL == 0)
            send_report(next, track);
    }
    xa_mix(stereo, frames);
}

// cc: unknown
bool cd_open_assets(const char *dir)
{
    snprintf(assets_dir, sizeof(assets_dir), "%s", dir);
    char path[1200];
    snprintf(path, sizeof(path), "%s/DIRINFO", dir);
    FILE *probe = fopen(path, "rb");
    if (!probe) {
        fprintf(stderr, "no game data in %s (build it with tools/make_assets.py)\n", dir);
        return false;
    }
    fclose(probe);

    /* Audio tracks go after the data area, each preceded by its 2-second pregap. */
    track_start[1] = LEAD_IN;
    track_count = 1;
    int pos = 300000;
    for (int t = 2; t <= MAX_TRACKS; t++) {
        snprintf(path, sizeof(path), "%s/music/track%02d.wav", dir, t);
        FILE *wav = fopen(path, "rb");
        if (!wav)
            break;
        pos += AUDIO_PREGAP;
        track_start[t] = pos;
        track_sectors[t] = (int)((file_size(wav) - WAV_HEADER) / RAW_SECTOR);
        pos += track_sectors[t];
        track_count = t;
        fclose(wav);
    }
    disc_end = pos;
    return true;
}

// cc: unknown
static void checksum(uint8_t *f)
{
    uint8_t x = 0;
    for (int i = 0; i < FRAME - 1; i++)
        x ^= f[i];
    f[FRAME - 1] = x;
}

// cc: unknown
static int clamp(int v, int lo, int hi)
{
    return v < lo ? lo : v > hi ? hi : v;
}

// cc: unknown
static int16_t clamp16(int32_t v)
{
    return (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
}

// cc: unknown
static int create_file(Card *c, const char *file, int blocks)
{
    if (blocks < 1 || find_file(c, file))
        return 0;
    int chain[BLOCKS], n = 0;
    for (int b = 1; b <= BLOCKS && n < blocks; b++)
        if ((get32(frame(c, b)) & 0xf0) == DIR_FREE)
            chain[n++] = b;
    if (n < blocks)
        return 0;
    for (int i = 0; i < n; i++) {
        uint8_t *d = frame(c, chain[i]);
        memset(d, 0, FRAME);
        put32(d, i == 0 ? DIR_FIRST : i == n - 1 ? DIR_LAST : DIR_MIDDLE);
        if (i == 0) {
            put32(d + 4, (uint32_t)(n * BLOCK));
            strncpy((char *)d + 0x0a, file, 20);
        }
        uint16_t next = i == n - 1 ? NO_NEXT : (uint16_t)(chain[i + 1] - 1);
        d[8] = (uint8_t)next;
        d[9] = (uint8_t)(next >> 8);
        checksum(d);
        memset(c->image + chain[i] * BLOCK, 0, BLOCK);
    }
    save_image(c);
    return chain[0];
}

// cc: unknown
static void decode_block(Voice *v)
{
    static const int filter_pos[5] = {0, 60, 115, 98, 122};
    static const int filter_neg[5] = {0, 0, -52, -55, -60};
    const u_char *block = &ram[(v->address * 8) & (SPU_RAM_SIZE - 1)];
    int shift = block[0] & 0x0f;
    int filter = (block[0] >> 4) & 7;
    if (shift > 12)
        shift = 9;
    if (filter > 4)
        filter = 4;
    v->flags = block[1];
    if (v->flags & FLAG_LOOP_START)
        v->repeat = (uint16_t)v->address;
    memmove(v->samples, v->samples + BLOCK_SAMPLES, 3 * sizeof(int16_t));
    for (int i = 0; i < BLOCK_SAMPLES; i++) {
        int nibble = (block[2 + i / 2] >> ((i & 1) * 4)) & 0xf;
        int32_t t = (int32_t)((uint32_t)nibble << 28) >> 28;
        int32_t s = t * (1 << (12 - shift)) +
                    (v->history[0] * filter_pos[filter] + v->history[1] * filter_neg[filter] + 32) / 64;
        int16_t sample = clamp16(s);
        v->history[1] = v->history[0];
        v->history[0] = sample;
        v->samples[3 + i] = sample;
    }
    v->decoded = true;
}

// cc: unknown
static void decode_macroblock(uint8_t *out)
{
    int32_t cr[64], cb[64], y[4][64];
    rl_decode_block(cr);
    idct_block(cr);
    rl_decode_block(cb);
    idct_block(cb);
    for (int i = 0; i < 4; i++) {
        rl_decode_block(y[i]);
        idct_block(y[i]);
    }
    for (int py = 0; py < 16; py++) {
        for (int px = 0; px < 16; px++) {
            int c = (py / 2) * 8 + px / 2;
            int r_off = (cr[c] * 359) >> 8;              /* 1.402 Cr */
            int g_off = (-(cb[c] * 88) - (cr[c] * 183)) >> 8; /* -0.3437 Cb - 0.7143 Cr */
            int b_off = (cb[c] * 454) >> 8;              /* 1.772 Cb */
            int luma = y[(py / 8) * 2 + px / 8][(py % 8) * 8 + px % 8];
            int r = clamp(luma + r_off, -128, 127) + 128;
            int g = clamp(luma + g_off, -128, 127) + 128;
            int b = clamp(luma + b_off, -128, 127) + 128;
            if (mdec_mode & 1) {
                uint8_t *p = out + (py * 16 + px) * 3;
                p[0] = (uint8_t)r;
                p[1] = (uint8_t)g;
                p[2] = (uint8_t)b;
            } else {
                u_short pixel = (u_short)((r >> 3) | (g >> 3) << 5 | (b >> 3) << 10 | (mdec_mode & 2 ? 0x8000 : 0));
                uint8_t *p = out + (py * 16 + px) * 2;
                p[0] = (uint8_t)pixel;
                p[1] = (uint8_t)(pixel >> 8);
            }
        }
    }
}

// cc: unknown
static int display_area(int *x, int *y, int *w, int *h)
{
    const RECT *d = &disp_env.disp;
    if (!display_enabled || d->w <= 0 || d->h <= 0)
        return 0;
    int words = disp_env.isrgb24 ? d->w * 3 / 2 : d->w;
    int lines = d->h < 240 ? 240 : d->h;
    *x = d->x & (VRAM_WIDTH - 1);
    *y = d->y & (VRAM_HEIGHT - 1);
    if (*x + words > VRAM_WIDTH)
        words = VRAM_WIDTH - *x;
    *w = disp_env.isrgb24 ? words * 2 / 3 : words;
    *h = *y + lines > VRAM_HEIGHT ? VRAM_HEIGHT - *y : lines;
    return 1;
}

// cc: unknown
static u_int draw_mode(int dfe, int dtd, int tpage)
{
    return 0xe1000000 | (dtd ? 0x200u : 0) | (dfe ? 0x400u : 0) | ((u_int)tpage & 0x9ff);
}

// cc: gcc-2.7.2
EM_BOOL emCDSpoolerCallback(double time, void* userData)
{
	int result;

	result = _eCdSpoolerFunc();

	if (result == 0)
	{
		eprintinfo("CD thread work done.\n");
		g_emCDSpoolerRunning = 0;
		return EM_FALSE;
	}

	return EM_TRUE;
}

// cc: unknown
static void envelope(Voice *v)
{
    switch (v->phase) {
    case ENV_ATTACK:
        envelope_tick(v, v->adsr1 >> 15, false, (v->adsr1 >> 10) & 0x1f, (v->adsr1 >> 8) & 3);
        if (v->level >= 0x7fff) {
            v->phase = ENV_DECAY;
            v->env_counter = 0;
        }
        break;
    case ENV_DECAY:
        envelope_tick(v, true, true, (v->adsr1 >> 4) & 0xf, 0);
        if (v->level <= ((v->adsr1 & 0xf) + 1) * 0x800) {
            v->phase = ENV_SUSTAIN;
            v->env_counter = 0;
        }
        break;
    case ENV_SUSTAIN:
        envelope_tick(v, v->adsr2 >> 15, (v->adsr2 >> 14) & 1, (v->adsr2 >> 8) & 0x1f, (v->adsr2 >> 6) & 3);
        break;
    case ENV_RELEASE:
        envelope_tick(v, (v->adsr2 >> 5) & 1, true, v->adsr2 & 0x1f, 0);
        if (v->level == 0)
            v->phase = ENV_OFF;
        break;
    default:
        break;
    }
}

// cc: unknown
static void envelope_tick(Voice *v, bool exponential, bool decrease, int shift, int step)
{
    int32_t adsr_step = 7 - step;
    if (decrease)
        adsr_step = ~adsr_step;
    adsr_step *= 1 << (shift < 11 ? 11 - shift : 0);
    uint32_t increment = 0x8000u >> (shift > 11 ? shift - 11 : 0);
    if (exponential && !decrease && v->level > 0x6000) {
        if (shift < 10) {
            adsr_step /= 4;
        } else if (shift >= 11) {
            increment /= 4;
        } else {
            adsr_step /= 2;
            increment /= 2;
        }
    } else if (exponential && decrease) {
        adsr_step = adsr_step * v->level / 0x8000;
    }
    if ((step | shift << 2) != 0x7f && increment == 0)
        increment = 1;
    v->env_counter += increment;
    if (!(v->env_counter & 0x8000))
        return;
    v->env_counter = 0;
    v->level += adsr_step;
    if (!decrease)
        v->level = v->level > 0x7fff ? 0x7fff : v->level;
    else if (v->level < 0)
        v->level = 0;
}

// cc: gcc-2.7.2
int erase(char* unk00)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: unknown
void etc_after_vblanks(int vblanks, void (*func)(void))
{
    timer_vblank = vblank_now() + vblanks;
    timer_func = func;
}

// cc: unknown
void etc_idle(void)
{
    wait_for_vblank(vblank_now() + 1);
}

// cc: unknown
void etc_service(void)
{
    int64_t now = vblank_now();
    if (vblanks_serviced < now) {
        while (vblanks_serviced < now) {
            vblanks_serviced++;
            pad_service();
            spu_service();
            if (vsync_callback)
                vsync_callback();
        }
        gpu_present();
        if (timer_func && vblanks_serviced >= timer_vblank) {
            void (*func)(void) = timer_func;
            timer_func = NULL;
            func();
        }
    }
    if (platform_pump_events())
        exit(0);
}

// cc: unknown
static int event_index(long event)
{
    long i = event - EVENT_BASE;
    return i >= 0 && i < MAX_EVENTS && events[i].used ? (int)i : -1;
}

// cc: unknown
static long file_size(FILE *f)
{
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    return size;
}

// cc: unknown
static int find_file(Card *c, const char *file)
{
    for (int b = 1; b <= BLOCKS; b++) {
        const uint8_t *d = frame(c, b);
        if (get32(d) == DIR_FIRST && strncmp((const char *)d + 0x0a, file, 20) == 0)
            return b;
    }
    return 0;
}

// cc: unknown
static DiscFile *find_sector(int sector)
{
    for (int i = 0; i < file_count; i++)
        if (sector >= files[i].start && sector < files[i].start + files[i].sectors)
            return &files[i];
    return NULL;
}

// cc: unknown
static int16_t fix12(int64_t v)
{
    v >>= 12;
    return (int16_t)(v < -0x8000 ? -0x8000 : v > 0x7fff ? 0x7fff : v);
}

// cc: unknown
static void format_image(Card *c)
{
    memset(c->image, 0, CARD_SIZE);
    uint8_t *h = frame(c, 0);
    h[0] = 'M';
    h[1] = 'C';
    checksum(h);
    for (int b = 1; b <= BLOCKS; b++) {
        uint8_t *d = frame(c, b);
        put32(d, DIR_FREE);
        d[8] = d[9] = 0xff;
        checksum(d);
    }
    for (int f = 16; f < 36; f++) {
        uint8_t *d = frame(c, f);
        put32(d, 0xffffffff);
        d[8] = d[9] = 0xff;
        checksum(d);
    }
    memcpy(frame(c, 63), frame(c, 0), FRAME);
}

// cc: unknown
static int formatted(const Card *c)
{
    return c->image[0] == 'M' && c->image[1] == 'C';
}

// cc: unknown
static uint8_t *frame(Card *c, int f)
{
    return c->image + f * FRAME;
}

// cc: unknown
static void free_frame(StreamFrame *f)
{
    free(f->data);
    memset(f, 0, sizeof(*f));
}

// cc: gcc-2.7.2
inline int fst_max(int a, int b)
{
	int diff = a - b;
	int dsgn = diff >> 31;
	return a - (diff & dsgn);
}

// cc: gcc-2.7.2
inline int fst_min(int a, int b)
{
	int diff = a - b;
	int dsgn = diff >> 31;
	return b + (diff & dsgn);
}

// cc: unknown
static uint32_t get32(const uint8_t *p)
{
    return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}

// cc: unknown
static uint32_t get_le32(const u_char *p)
{
    return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}

// cc: unknown
void gpu_present(void)
{
    int x, y, w, h;
    if (!display_area(&x, &y, &w, &h))
        platform_present(NULL, 0, 0, 0);
    else if (disp_env.isrgb24)
        platform_present_rgb24((const uint8_t *)&vram[y][x], w, h, VRAM_WIDTH * 2);
    else
        platform_present(&vram[y][x], w, h, VRAM_WIDTH);
}

// cc: unknown
int gpu_save_display(const char *path)
{
    int x, y, w, h;
    if (!display_area(&x, &y, &w, &h))
        return 0;
    if (disp_env.isrgb24)
        return platform_save_bmp_rgb24(path, (const uint8_t *)&vram[y][x], w, h, VRAM_WIDTH * 2);
    return platform_save_bmp(path, &vram[y][x], w, h, VRAM_WIDTH);
}

// cc: unknown
int gpu_save_vram(const char *path)
{
    return platform_save_bmp(path, &vram[0][0], VRAM_WIDTH, VRAM_HEIGHT, VRAM_WIDTH);
}

// cc: unknown
u_short *gpu_vram(void)
{
    return &vram[0][0];
}

// cc: unknown
static bool has_suffix(const char *s, const char *suffix)
{
    size_t n = strlen(s), m = strlen(suffix);
    return n >= m && strcmp(s + n - m, suffix) == 0;
}

// cc: unknown
static void idct_block(int32_t blk[64])
{
    int32_t tmp[64];
    for (int v = 0; v < 8; v++) {
        for (int x = 0; x < 8; x++) {
            int32_t sum = 0;
            for (int u = 0; u < 8; u++)
                sum += blk[v * 8 + u] * idct_matrix[u][x];
            tmp[v * 8 + x] = (sum + (1 << 12)) >> 13;
        }
    }
    for (int y = 0; y < 8; y++) {
        for (int x = 0; x < 8; x++) {
            int64_t sum = 0;
            for (int v = 0; v < 8; v++)
                sum += (int64_t)tmp[v * 8 + x] * idct_matrix[v][y];
            blk[y * 8 + x] = (int32_t)((sum + (1 << 18)) >> 19);
        }
    }
}

// cc: gcc-2.7.2
int ioctl(int unk00, int unk01, int unk02)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: ASPSX
static void lain_legacy_setloc(u_char com, u_char* param)
{
	if (param && PsyX_IsCDImageInit() && (com == CdlSetloc || com == CdlReadN || com == CdlReadS || com == CdlSeekL || com == CdlSeekP))
		vfseek(&g_imageFile, CdPosToInt((CdlLOC*)param) * g_cdSectorSize, SEEK_SET);
}

// cc: unknown
static struct DIRENTRY *list_from(struct DIRENTRY *dir)
{
    for (; list_next <= BLOCKS; list_next++) {
        const uint8_t *d = frame(list_card, list_next);
        if (get32(d) != DIR_FIRST)
            continue;
        memset(dir, 0, sizeof(*dir));
        memcpy(dir->name, d + 0x0a, 20);
        dir->name[19] = '\0';
        dir->attr = (long)get32(d);
        dir->size = (long)get32(d + 4);
        dir->head = list_next;
        list_next++;
        return dir;
    }
    return NULL;
}

// cc: unknown
static void load_rotation(const MATRIX *m)
{
    memcpy(gte.rt, m->m, sizeof(gte.rt));
}

// cc: gcc-2.7.2
int lseek(int unk00, int unk01, int unk02)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: unknown
static int msf_to_int(int m, int s, int f) { return (m * 60 + s) * 75 + f; }

// cc: unknown
static void negcon_service(uint16_t buttons)
{
    PlatformAnalog a;
    platform_pad_analog(&a);
    if (buttons & 0x4000)
        a.i = 0xff;
    if (buttons & 0x8000)
        a.ii = 0xff;
    if (buttons & 0x0400)
        a.l = 0xff;
    uint16_t raw = (uint16_t)~(buttons & ~(0x4000 | 0x8000 | 0x0400));
    pad_buffer[0][1] = PAD_ID_NEGCON;
    pad_buffer[0][2] = (u_char)(raw & 0xff);
    pad_buffer[0][3] = (u_char)(raw >> 8);
    pad_buffer[0][4] = a.twist;
    pad_buffer[0][5] = a.i;
    pad_buffer[0][6] = a.ii;
    pad_buffer[0][7] = a.l;
}

// cc: unknown
static u_short next_code(void)
{
    return mdec_in < mdec_in_end ? *mdec_in++ : EOB_CODE;
}

// cc: unknown
static void open_cards(void)
{
    if (opened)
        return;
    opened = 1;
    for (int s = 0; s < 2; s++) {
        Card *c = &cards[s];
        c->present = 0;
        if (!paths_given)
            c->has_path = platform_card_path(s, c->path, sizeof(c->path));
        FILE *f = c->has_path ? fopen(c->path, "rb") : NULL;
        if (f) {
            c->present = fread(c->image, 1, CARD_SIZE, f) == CARD_SIZE;
            fclose(f);
        } else if (s == 0) {
            format_image(c);
            c->present = 1;
            save_image(c);
        }
    }
}

// cc: unknown
static bool open_track(int t)
{
    if (track_file_number == t)
        return track_file != NULL;
    if (track_file)
        fclose(track_file);
    char path[1200];
    snprintf(path, sizeof(path), "%s/music/track%02d.wav", assets_dir, t);
    track_file = fopen(path, "rb");
    track_file_number = t;
    return track_file != NULL;
}

// cc: unknown
void pad_script(int at, int hold, unsigned buttons)
{
    if (script_count < SCRIPT_MAX) {
        script[script_count].at = at;
        script[script_count].hold = hold > 0 ? hold : SCRIPT_HOLD;
        script[script_count].buttons = (uint16_t)buttons;
        script_count++;
    }
}

// cc: unknown
void pad_service(void)
{
    if (!pad_started || !pad_buffer[0] || pad_buffer_len[0] < 4)
        return;
    vblanks_since_start++;
    uint16_t buttons = platform_pad_buttons() | scripted_buttons();
    pad_buffer[0][0] = 0x00;
    if (negcon && pad_buffer_len[0] >= 8) {
        negcon_service(buttons);
        return;
    }
    uint16_t raw = (uint16_t)~buttons;
    pad_buffer[0][1] = PAD_ID_DIGITAL;
    pad_buffer[0][2] = (u_char)(raw & 0xff);
    pad_buffer[0][3] = (u_char)(raw >> 8);
}

// cc: unknown
void pad_set_negcon(bool on)
{
    negcon = on;
}

// cc: unknown
static void put32(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16);
    p[3] = (uint8_t)(v >> 24);
}

// cc: gcc-2.7.2
int read(int unk00, void* unk01, int unk02)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: gcc-2.7.2
int rename(char* unk00, char* unk01)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: unknown
static u_long ring_used(void)
{
    u_long n = 0;
    for (int i = 0; i < STREAM_SLOTS; i++)
        if (stream_frames[i].used)
            n += (u_long)stream_frames[i].chunks;
    return n;
}

// cc: unknown
static void rl_decode_block(int32_t blk[64])
{
    memset(blk, 0, 64 * sizeof(int32_t));
    u_short n = next_code();
    while (n == EOB_CODE && mdec_in < mdec_in_end)
        n = next_code();
    int qscale = n >> 10;
    int k = 0;
    int val = signed10(n) * quant_matrix[0];
    for (;;) {
        if (qscale == 0)
            val = signed10(n) * 2;
        val = clamp(val, -0x400, 0x3ff);
        if (qscale > 0)
            blk[zigzag[k]] = val;
        else
            blk[k] = val;
        n = next_code();
        k += (n >> 10) + 1;
        if (k > 63)
            break;
        val = (signed10(n) * quant_matrix[zigzag[k]] * qscale + 4) / 8;
    }
}

// cc: unknown
static void run_packet(const OT_TAG *p)
{
    gpu_gp0((const u_int *)((const u_char *)p + sizeof(OT_TAG)), (int)p->len);
}

// cc: unknown
static short saturate(int v)
{
    return (short)(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
}

// cc: unknown
static void save_image(Card *c)
{
    if (!c->has_path)
        return;
    FILE *f = fopen(c->path, "wb");
    if (!f)
        return;
    fwrite(c->image, 1, CARD_SIZE, f);
    fclose(f);
}

// cc: unknown
static uint16_t scripted_buttons(void)
{
    uint16_t buttons = 0;
    for (int i = 0; i < script_count; i++)
        if (vblanks_since_start >= script[i].at && vblanks_since_start < script[i].at + script[i].hold)
            buttons |= script[i].buttons;
    return buttons;
}

// cc: unknown
static void send_report(int sector, int track)
{
    if (!ready_callback || !(drive_mode & CdlModeRept))
        return;
    u_char result[8] = {STAT_PLAYING, (u_char)bcd(track), 1,
                        (u_char)bcd(sector / (60 * 75)), (u_char)bcd(sector / 75 % 60),
                        (u_char)bcd(sector % 75), 0, 0};
    ready_callback(CdlDataReady, result);
}

// cc: unknown
static int signed10(unsigned v)
{
    return (int)(v & 0x3ff) - (int)((v & 0x200) << 1);
}

// cc: unknown
static int sin_quadrants(int a)
{
    if (a <= 0x800)
        return a <= 0x400 ? rsin_table[a] : rsin_table[0x800 - a];
    return a <= 0xc00 ? -rsin_table[a - 0x800] : -rsin_table[0x1000 - a];
}

// cc: unknown
void spu_mix(short *stereo, int frames)
{
    cd_audio_read(stereo, frames);
    for (int i = 0; i < frames; i++) {
        int32_t l = stereo[i * 2] * common.cd.volume.left >> 15;
        int32_t r = stereo[i * 2 + 1] * common.cd.volume.right >> 15;
        for (int v = 0; v < VOICES; v++)
            if (voices[v].phase != ENV_OFF)
                voice_sample(v, &l, &r);
        l = clamp16(l);
        r = clamp16(r);
        stereo[i * 2] = clamp16(l * common.mvol.left >> 14);
        stereo[i * 2 + 1] = clamp16(r * common.mvol.right >> 14);
    }
}

// cc: unknown
const u_char *spu_ram(void)
{
    return ram;
}

// cc: unknown
void spu_service(void)
{
    int64_t start = vblanks_mixed * SPU_RATE * 1001 / 60000;
    vblanks_mixed++;
    int frames = (int)(vblanks_mixed * SPU_RATE * 1001 / 60000 - start);
    short out[MAX_VBLANK_FRAMES * 2];
    spu_mix(out, frames);
    platform_audio_push(out, frames);
}

// cc: unknown
static void stop_streaming(void)
{
    streaming = false;
    abandon_building();
    xa_reset();
}

// cc: unknown
static void stream_advance(int frames)
{
    int speed = (stream_mode & CdlModeSpeed) ? 150 : 75;
    stream_clock += (int64_t)frames * speed;
    while (streaming && stream_clock >= 44100) {
        stream_clock -= 44100;
        stream_read_sector();
    }
}

// cc: unknown
static void stream_read_sector(void)
{
    DiscFile *df = find_sector(read_pos);
    if (!df || !df->raw) {
        stop_streaming();
        return;
    }
    u_char raw[RAW_SECTOR];
    fseek(df->file, (long)(read_pos - df->start) * RAW_SECTOR, SEEK_SET);
    if (fread(raw, 1, RAW_SECTOR, df->file) != RAW_SECTOR) {
        stop_streaming();
        return;
    }
    read_pos++;
    u_char submode = raw[18];
    if ((submode & SUBMODE_AUDIO) && (submode & SUBMODE_FORM2)) {
        if (stream_mode & CdlModeRT)
            xa_decode_sector(raw);
    } else if (stream_mode & CdlModeStream) {
        stream_video_sector(raw + RAW_DATA_OFFSET);
    }
}

// cc: unknown
static void stream_video_sector(const u_char *data)
{
    if ((data[0] | data[1] << 8) != 0x0160 || (data[2] | data[3] << 8) != 0x8001)
        return;
    int chunk = data[4] | data[5] << 8, chunks = data[6] | data[7] << 8;
    u_long frame = get_le32(data + 8);
    if (frame < stream_first || frame > stream_last || chunks <= 0)
        return;
    if (chunk == 0) {
        abandon_building();
        if (ring_used() + (u_long)chunks > ring_sectors)
            return;
        for (int i = 0; i < STREAM_SLOTS && !building; i++)
            if (!stream_frames[i].used)
                building = &stream_frames[i];
        if (!building)
            return;
        building->used = true;
        building->frame = frame;
        building->chunks = chunks;
        building->data = calloc(1, (size_t)chunks * STR_PAYLOAD + STR_PADDING);
        for (int i = 0; i < STR_HEADER / 4; i++)
            building->header[i] = get_le32(data + i * 4);
    }
    if (!building || building->frame != frame || building->received != chunk) {
        abandon_building();
        return;
    }
    memcpy((u_char *)building->data + (size_t)chunk * STR_PAYLOAD, data + STR_HEADER, STR_PAYLOAD);
    if (++building->received == building->chunks) {
        building->complete = true;
        building->sequence = next_sequence++;
        building = NULL;
    }
}

// cc: unknown
static u_int texture_window(const RECT *tw)
{
    if (!tw || tw->w == 0 || tw->h == 0)
        return 0xe2000000;
    u_int mask_x = (u_int)((-tw->w) & 0xff) >> 3, mask_y = (u_int)((-tw->h) & 0xff) >> 3;
    u_int ofs_x = (u_int)(tw->x & 0xff) >> 3, ofs_y = (u_int)(tw->y & 0xff) >> 3;
    return 0xe2000000 | mask_x | mask_y << 5 | ofs_x << 10 | ofs_y << 15;
}

// cc: unknown
static int transfer(int fd, uint8_t *in, const uint8_t *out, int n)
{
    if (fd < 0 || fd >= MAX_FILES || !files[fd].used || n < 0 || n % FRAME != 0)
        return -1;
    Card *c = files[fd].card;
    int done = 0;
    while (done < n && files[fd].pos < files[fd].size) {
        int b = block_at(c, files[fd].first, files[fd].pos);
        if (b == 0)
            break;
        int at = files[fd].pos % BLOCK;
        int chunk = BLOCK - at;
        if (chunk > n - done)
            chunk = n - done;
        uint8_t *data = c->image + b * BLOCK + at;
        if (in)
            memcpy(in + done, data, (size_t)chunk);
        else
            memcpy(data, out + done, (size_t)chunk);
        done += chunk;
        files[fd].pos += chunk;
    }
    if (out && done > 0)
        save_image(c);
    return done;
}

// cc: unknown
static int unbcd(int v) { return (v >> 4) * 10 + (v & 15); }

// cc: gcc-2.7.2
int undelete(char* unk00)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: unknown
static int64_t vblank_now(void)
{
    if (clock_start == 0)
        clock_start = platform_ticks_ns();
    return (int64_t)((platform_ticks_ns() - clock_start) * 3 / 50050000);
}

// cc: unknown
static uint64_t vblank_time_ns(int64_t vblank)
{
    return clock_start + (uint64_t)vblank * 50050000 / 3;
}

// cc: gcc-2.7.2
size_t vfread(void* _Buffer, size_t _ElementSize, size_t _ElementCount, VFILE* _Stream)
{
	if (_Stream->fp)
		return fread(_Buffer, _ElementSize, _ElementCount, _Stream->fp);

	size_t num_to_read = _ElementSize * _ElementCount;

	if ((_Stream->curPtr + num_to_read) - _Stream->basePtr > _Stream->size)
	{
		// subtract difference
		num_to_read -= ((_Stream->curPtr + num_to_read) - (_Stream->basePtr + _Stream->size));
	}

	memcpy(_Buffer, _Stream->curPtr, num_to_read);

	// don't forget to advance
	_Stream->curPtr += num_to_read;

	return _ElementCount;
}

// cc: gcc-2.7.2
int vfseek(VFILE* _Stream, int  _Offset, int   _Origin)
{
	if (_Stream->fp)
		return fseek(_Stream->fp, _Offset, _Origin);

	if (_Origin == SEEK_SET)
		_Stream->curPtr = _Stream->basePtr + _Offset;
	else if (_Origin == SEEK_CUR)
		_Stream->curPtr += _Offset;
	else if (_Origin == SEEK_END)
		_Stream->curPtr = _Stream->basePtr + _Stream->size + _Offset;

	return 0;
}

// cc: gcc-2.7.2
int vftell(VFILE* _Stream)
{
	if (_Stream->fp)
		return ftell(_Stream->fp);

	return _Stream->curPtr - _Stream->basePtr;
}

// cc: unknown
static void vlc_fill(const char *code, VlcEntry entry)
{
    int length = (int)strlen(code);
    unsigned value = 0;
    for (int i = 0; i < length; i++)
        value = value << 1 | (unsigned)(code[i] - '0');
    entry.length = (uint8_t)length;
    unsigned first = value << (VLC_BITS - length), count = 1u << (VLC_BITS - length);
    for (unsigned i = 0; i < count; i++)
        vlc_table[first + i] = entry;
}

// cc: unknown
static void vlc_init(void)
{
    for (size_t i = 0; i < sizeof(ac_codes) / sizeof(ac_codes[0]); i++)
        vlc_fill(ac_codes[i].code, (VlcEntry){VLC_COEFF, 0, ac_codes[i].run, ac_codes[i].level});
    vlc_fill("10", (VlcEntry){VLC_EOB, 0, 0, 0});
    vlc_fill("000001", (VlcEntry){VLC_ESCAPE, 0, 0, 0});
    vlc_ready = true;
}

// cc: unknown
static void voice_sample(int index, int32_t *left, int32_t *right)
{
    Voice *v = &voices[index];
    if (!v->decoded)
        decode_block(v);
    int s = (int)(v->counter >> 12);
    int g = (int)(v->counter >> 4) & 0xff;
    int32_t out = (spu_gauss[0xff - g] * v->samples[s] >> 15) + (spu_gauss[0x1ff - g] * v->samples[s + 1] >> 15) +
                  (spu_gauss[0x100 + g] * v->samples[s + 2] >> 15) + (spu_gauss[g] * v->samples[s + 3] >> 15);
    out = out * v->level >> 15;
    *left += out * (int16_t)(v->volume[0] << 1) >> 15;
    *right += out * (int16_t)(v->volume[1] << 1) >> 15;

    envelope(v);
    v->counter += v->pitch > 0x3fff ? 0x4000 : v->pitch;
    if ((v->counter >> 12) >= BLOCK_SAMPLES) {
        v->counter -= BLOCK_SAMPLES << 12;
        if (v->flags & FLAG_LOOP_END) {
            endx |= 1u << index;
            v->address = v->repeat;
            if (!(v->flags & FLAG_LOOP_REPEAT)) {
                v->phase = ENV_RELEASE;
                v->level = 0;
            }
        } else {
            v->address += BLOCK_BYTES / 8;
        }
        v->decoded = false;
    }
}

// cc: unknown
static uint16_t volume_register(short volume, short mode)
{
    static bool warned;
    if (mode != 0 && !warned) {
        fprintf(stderr, "libspu: volume mode %d is played as direct volume\n", mode);
        warned = true;
    }
    return (uint16_t)(volume & 0x7fff);
}

// cc: unknown
static void wait_for_vblank(int64_t target)
{
    while (vblank_now() < target) {
        platform_sleep_until_ns(vblank_time_ns(target));
        etc_service();
    }
    etc_service();
}

// cc: gcc-2.7.2
int write(int unk00, void* unk01, int unk02)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: unknown
static void xa_decode_sector(const u_char *raw)
{
    static const int k0[4] = {0, 60, 115, 98}, k1[4] = {0, 0, -52, -55};
    u_char coding = raw[19];
    bool stereo = coding & 1, eight_bit = coding & 0x10;
    int units = eight_bit ? 4 : 8;
    xa_rate = (coding & 4) ? 18900 : 37800;
    const u_char *data = raw + 24;
    for (int g = 0; g < 18; g++) {
        const u_char *group = data + g * 128;
        int16_t out[2][224];
        int count[2] = {0, 0};
        for (int u = 0; u < units; u++) {
            int param = group[4 + u];
            int shift = param & 0xf, filter = (param >> 4) & 3;
            if (shift > 12)
                shift = 9;
            int ch = stereo ? (u & 1) : 0;
            int32_t *h = xa_history[ch];
            for (int j = 0; j < 28; j++) {
                int32_t t;
                if (eight_bit) {
                    t = (int32_t)(int16_t)(group[16 + j * 4 + u] << 8);
                } else {
                    int b = group[16 + j * 4 + u / 2];
                    t = (int32_t)(int16_t)(((u & 1) ? b >> 4 : b & 0xf) << 12);
                }
                int32_t s = clamp16((t >> shift) + ((h[0] * k0[filter] + h[1] * k1[filter] + 32) >> 6));
                h[1] = h[0];
                h[0] = s;
                out[ch][count[ch]++] = (int16_t)s;
            }
        }
        for (int i = 0; i < count[0] && xa_count < XA_FIFO; i++) {
            int at = (xa_head + xa_count++) % XA_FIFO;
            xa_fifo[at][0] = out[0][i];
            xa_fifo[at][1] = stereo ? out[1][i] : out[0][i];
        }
    }
}

// cc: unknown
static void xa_mix(short *stereo, int frames)
{
    for (int i = 0; i < frames; i++) {
        xa_step += xa_rate;
        while (xa_step >= 44100) {
            xa_step -= 44100;
            xa_from[0] = xa_to[0];
            xa_from[1] = xa_to[1];
            if (xa_count > 0) {
                xa_to[0] = xa_fifo[xa_head][0];
                xa_to[1] = xa_fifo[xa_head][1];
                xa_head = (xa_head + 1) % XA_FIFO;
                xa_count--;
            } else {
                xa_to[0] = xa_to[1] = 0;
            }
        }
        if (audio_muted)
            continue;
        int l = xa_from[0] + (xa_to[0] - xa_from[0]) * xa_step / 44100;
        int r = xa_from[1] + (xa_to[1] - xa_from[1]) * xa_step / 44100;
        short *out = &stereo[i * 2];
        out[0] = saturate(out[0] + ((l * mix.val0 + r * mix.val3) >> 7));
        out[1] = saturate(out[1] + ((r * mix.val2 + l * mix.val1) >> 7));
    }
}

// cc: unknown
static void xa_reset(void)
{
    xa_head = xa_count = 0;
    xa_step = 0;
    memset(xa_history, 0, sizeof(xa_history));
    memset(xa_from, 0, sizeof(xa_from));
    memset(xa_to, 0, sizeof(xa_to));
}
