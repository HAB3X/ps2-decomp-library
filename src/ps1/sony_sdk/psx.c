/* psx: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: ASPSX
VECTOR* ApplyMatrix(MATRIX* m, SVECTOR* v0, VECTOR* v1)
{
#if 1
	// correct Psy-Q implementation
	gte_SetRotMatrix(m);
	gte_ldv0(v0);
	gte_rtv0();
	gte_stlvnl(v1);
#else
	APPLYMATRIX(m, v0, v1);
#endif
	return v1;
}

// cc: ASPSX
SVECTOR* ApplyMatrixSV(MATRIX* m, SVECTOR* v0, SVECTOR* v1)
{
#if 1
	// correct Psy-Q implementation
	gte_SetRotMatrix(m);
	gte_ldv0(v0);
	gte_rtv0();
	gte_stsv(v1);
#else
	APPLYMATRIX(m, v0, v1);
#endif
	return v1;
}

// cc: ASPSX
VECTOR* ApplyRotMatrix(SVECTOR* v0, VECTOR* v1)
{
#if 1
	// correct Psy-Q implementation
	gte_ldv0(v0);
	gte_rtv0();
	gte_stlvnl(v1);
#else
	MATRIX temp;
	gte_ReadRotMatrix(&temp);

	MATRIX* m = &temp;

	APPLYMATRIX(m, v0, v1);
#endif
	return v1;
}

// cc: ASPSX
VECTOR* ApplyRotMatrixLV(VECTOR* v0, VECTOR* v1)
{
#if 1
	// correct Psy-Q implementation
	VECTOR tmpHI;
	VECTOR tmpLO;

	tmpHI.vx = v0->vx;
	tmpHI.vy = v0->vy;
	tmpHI.vz = v0->vz;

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
		tmpLO.vx *= 8;
	else
		tmpLO.vx <<= 3;

	if (tmpLO.vy < 0)
		tmpLO.vy *= 8;
	else
		tmpLO.vy <<= 3;

	if (tmpLO.vz < 0)
		tmpLO.vz *= 8;
	else
		tmpLO.vz <<= 3;

	gte_stlvnl(&tmpHI);

	v1->vx = tmpHI.vx + tmpLO.vx;
	v1->vy = tmpHI.vy + tmpLO.vy;
	v1->vz = tmpHI.vz + tmpLO.vz;
#else
	MATRIX temp;
	gte_ReadRotMatrix(&temp);

	MATRIX* m = &temp;

	APPLYMATRIX(m, v0, v1);
#endif
	return v1;
}

// cc: ASPSX
u_long* BreakDraw(void)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: ASPSX
int CdDiskReady(int mode)
{
	//PSYX_UNIMPLEMENTED();
	return CdlComplete;
}

// cc: ASPSX
int CdReadFile(char* file, u_long* addr, int nbyte)
{
	CdlFILE fp;

	if (CdSearchFile(&fp, file) != NULL)
	{
		int nSectors;
		nSectors = (fp.size / (SECTOR_SIZE * 4)) + 1;
		
		CdControlB(CdlSetloc, (u_char*)&fp.pos, NULL);
		CdRead(nSectors, (u_long*)addr, 0);

		if (nbyte == 0)
			nbyte = fp.size;

		return nbyte;
	}

	return -1;
}

// cc: ASPSX
CdlFILE* CdSearchFile(CdlFILE* fp, char* name)
{
	char pathPart[16];
	int tocLocalOffset;
	TOC* toc;
	int pathOfs;
	int dirLevel;

	Sector sector;

	memset(fp, 0, sizeof(CdlFILE));

	if (!PsyX_CD_CheckImageAvailable())
		return NULL;

	if (!g_cdReadDoneFlag)
	{
		// deny request
		eprintwarn("CdSearchFile called while in 'CdlReadS'\n");
		return NULL;
	}

#ifdef _DEBUG
	eprintf("CdSearchFile: %s\n", name);
#endif
	
	dirLevel = 0;
	
	// go to sector 22
	vfseek(&g_imageFile, CD_ROOT_DIRECTORY_SECTOR * g_cdSectorSize, SEEK_SET);
	vfread(&sector, sizeof(Sector), 1, &g_imageFile);
	
	toc = (TOC*)&sector.data[0];
	tocLocalOffset = 0;

	if (name[0] == '\\')
		name++;

	pathOfs = GetCurrentDirName(pathPart, name);

	while (toc->tocEntryLength != 0)
	{
		char* itemNameStr = (char*)&sector.data[tocLocalOffset + sizeof(TOC)];

		// skip . and .. for now
		if (*itemNameStr == 0 || *itemNameStr == 1)
		{
			tocLocalOffset += toc->tocEntryLength;
			toc = (TOC*)&sector.data[tocLocalOffset];
			
			continue;
		}
		
		if (!strcmp(itemNameStr, pathPart))
		{
			if(toc->flags & 2) // is directory
			{
				// get next directory name
				pathOfs += GetCurrentDirName(pathPart, name + pathOfs + 1) + 1;

				// read the needed sector with directory contents
				dirLevel++;
				vfseek(&g_imageFile, toc->sectorPosition[0] * g_cdSectorSize, SEEK_SET);
				vfread(&sector, sizeof(Sector), 1, &g_imageFile);

				tocLocalOffset = 0;;
				toc = (TOC*)&sector.data[tocLocalOffset];
				continue;
			}
			
			memcpy(fp->name, itemNameStr, toc->nameLength);
			
			fp->size = toc->fileSize[0];
			
			vfseek(&g_imageFile, toc->sectorPosition[0] * g_cdSectorSize, SEEK_SET);
			vfread(&sector, sizeof(Sector), 1, &g_imageFile);
			
			fp->pos.minute = sector.addr[0];
			fp->pos.second = sector.addr[1];
			fp->pos.sector = sector.addr[2];

#if _DEBUG
			eprintf("Found\n");
#endif
			return fp;
		}

		tocLocalOffset += toc->tocEntryLength;
		toc = (TOC*)&sector.data[tocLocalOffset];
	}

	return NULL;
}

// cc: ASPSX
int ChangeTh(int unk00)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: ASPSX
int ClearImage2(RECT16* rect, u_char r, u_char g, u_char b)
{
	GR_ClearVRAM(rect->x, rect->y, rect->w, rect->h, r, g, b);

	// TODO: clear all affected backbuffers
	if (ClearTouchesDisplay(rect)) // lain
		GR_Clear(rect->x, rect->y, rect->w, rect->h, r, g, b);
	return 0;
}

// cc: ASPSX
static int ClearTouchesDisplay(const RECT16* rect)
{
	const RECT16* d = &activeDispEnv.disp;
	return rect->x < d->x + d->w && d->x < rect->x + rect->w &&
		rect->y < d->y + d->h && d->y < rect->y + rect->h;
}

// cc: ASPSX
int CloseTh(int unk00)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: ASPSX
void ColorCol(VECTOR* v0, CVECTOR* v1, CVECTOR* v2)
{
	gte_ColorCol(v0, v1, v2);
}

// cc: ASPSX
void ColorDpq(VECTOR* v0, CVECTOR* v1, int p, CVECTOR* v2)
{
	gte_ColorDpq(v0, v1, p, v2);
}

// cc: ASPSX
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

// cc: ASPSX
void DisablePAD()
{
	PSYX_UNIMPLEMENTED();
}

// cc: ASPSX
void DpqColor(CVECTOR* v0, int p, CVECTOR* v1)
{
	gte_DpqColor(v0, &p, v1);
}

// cc: ASPSX
void EnablePAD()
{
	PSYX_UNIMPLEMENTED();
}

// cc: ASPSX
void Exception()
{
	PSYX_UNIMPLEMENTED();
}

// cc: ASPSX
int Exec(struct EXEC * unk00, int unk01, char** unk02)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: ASPSX
void GetConf(unsigned int* unk00, unsigned int* unk01, unsigned int* unk02)
{
	PSYX_UNIMPLEMENTED();
}

// cc: ASPSX
unsigned long GetCr()
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: ASPSX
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

// cc: ASPSX
unsigned long GetGp()
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: ASPSX
unsigned long GetSp()
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: ASPSX
unsigned long GetSr()
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: ASPSX
unsigned long GetSysSp()
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: ASPSX
int InitPAD(char * unk00, int unk01, char* unk02, int unk03)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: ASPSX
u_long* KanjiFntFlush(int id)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: ASPSX
int KanjiFntOpen(int x, int y, int w, int h, int dx, int dy, int cx, int cy, int isbg, int n)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: ASPSX
int Krom2RawAdd(unsigned int unk00)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: ASPSX
int Krom2RawAdd2(unsigned short unk00)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: ASPSX
int Load(char * unk00, struct EXEC* unk01)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: ASPSX
int LoadExec(char * unk00, unsigned int unk01, unsigned int unk02)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: ASPSX
int LoadImage2(RECT16* rect, u_int* p /* lain: was u_long* */)
{
	GR_CopyVRAM((unsigned short*)p, 0, 0, rect->w, rect->h, rect->x, rect->y);

	// simulate immediate mode
	GR_UpdateVRAM();
	GR_ReadFramebufferDataToVRAM();

	return 0;
}

// cc: ASPSX
int LoadTest(char*  unk00, struct EXEC* unk01)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: ASPSX
void LocalLight(SVECTOR* v0, VECTOR* v1)
{
	gte_LocalLight(v0, v1);
}

// cc: ASPSX
void NormalColor(SVECTOR* v0, CVECTOR* v1)
{
	gte_NormalColor(v0, v1);
}

// cc: ASPSX
void NormalColor3(SVECTOR* v0, SVECTOR* v1, SVECTOR* v2, CVECTOR* v3, CVECTOR* v4, CVECTOR* v5)
{
	gte_NormalColor3(v0, v1, v2, v3, v4, v5);
}

// cc: ASPSX
void NormalColorCol(SVECTOR* v0, CVECTOR* v1, CVECTOR* v2)
{
	gte_NormalColorCol(v0, v1, v2);
}

// cc: ASPSX
void NormalColorCol3(SVECTOR* v0, SVECTOR* v1, SVECTOR* v2, CVECTOR* v3, CVECTOR* v4, CVECTOR* v5, CVECTOR* v6)
{
	gte_NormalColorCol3(v0,v1,v2,v3,v4,v5,v6);
}

// cc: ASPSX
void NormalColorDpq(SVECTOR* v0, CVECTOR* v1, int p, CVECTOR* v2)
{
	gte_NormalColorDpq(v0, v1, p, v2);
}

// cc: ASPSX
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

// cc: ASPSX
int OpenTh(int(*func)(), unsigned int unk01, unsigned int unk02)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: ASPSX
int PadChkVsync()
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: ASPSX
unsigned int PadEnableCom(unsigned int unk00)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: ASPSX
void PadEnableGun(unsigned char unk00)
{
	PSYX_UNIMPLEMENTED();
}

// cc: ASPSX
int PadGetState(int port)
{
	int mtap, slot;

	mtap = port & 3;
	slot = (mtap * 2) + (port >> 4) & 1;

	return PsyX_Pad_GetStatus(mtap, slot) ? PadStateStable : PadStateDiscon;
}

// cc: ASPSX
int PadInfoAct(int port, int acno, int term)
{
	return 0;
}

// cc: ASPSX
int PadInfoComb(int unk00, int unk01, int unk02)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: ASPSX
void PadInitGun(unsigned char* unk00, int unk01)
{
	PSYX_UNIMPLEMENTED();
}

// cc: ASPSX
void PadInitMtap(unsigned char* slot1, unsigned char* slot2)
{
	PSYX_UNIMPLEMENTED();
	PsyX_Pad_InitPad(0, slot1);
	PsyX_Pad_InitPad(1, slot2);
}

// cc: ASPSX
void PadRemoveGun()
{
	PSYX_UNIMPLEMENTED();
}

// cc: ASPSX
void PadSetAct(int port, unsigned char* table, int len)
{
	int mtap, slot;

	mtap = port & 3;
	slot = (mtap * 2) + (port >> 4) & 1;

	PsyX_Pad_Vibrate(mtap, slot, table, len);
}

// cc: ASPSX
int PadSetActAlign(int port, unsigned char* table)
{
	return 1;
}

// cc: ASPSX
void PadStartCom()
{
	g_padCommEnable = 1;
}

// cc: ASPSX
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

// cc: ASPSX
void PsyX_CDFS_Init(const char* imageFileName, int track /*= 0*/, int sectorSize /*= 0*/)
{
	g_UseCDImage = 1;

	strcpy(g_cdImageBinaryFileName, imageFileName);

	if (track > 0)
		g_cdCurrentTrack = track;
	
	if (sectorSize > 0)
		g_cdSectorSize = sectorSize;
}

// cc: ASPSX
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

// cc: ASPSX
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

// cc: ASPSX
int PsyX_IsCDImageInit()
{
	return g_imageFile.fp != NULL || g_imageFile.basePtr != NULL;
}

// cc: ASPSX
int RotAverageNclip4(SVECTOR* v0, SVECTOR* v1, SVECTOR* v2, SVECTOR* v3, long* sxy0, long* sxy1, long* sxy2, long* sxy3, long* p, long* otz, long* flag)
{
	gte_ldv3(v0, v1, v2);
	gte_rtpt();
	gte_stflg(flag);

	gte_nclip();

	int opz;
	gte_stopz(&opz);

	if (opz > 0)
	{
		gte_stsxy3(sxy0, sxy1, sxy2);

		gte_ldv0(v3);

		gte_rtps();

		gte_stsxy(sxy3);
		gte_stdp(p);
		gte_stflg(flag);

		gte_avsz4();

		gte_stotz(otz);
	}

	return opz;
}

// cc: ASPSX
MATRIX* RotMatrixX(int r, MATRIX* m)
{
	// correct Psy-Q implementation
	int s0 = rsin(r);
	int c0 = rcos(r);
	int t1, t2;
	t1 = m->m[1][0];
	t2 = m->m[2][0];
	m->m[1][0] = FIXED(t1 * c0 - t2 * s0);
	m->m[2][0] = FIXED(t1 * s0 + t2 * c0);
	t1 = m->m[1][1];
	t2 = m->m[2][1];
	m->m[1][1] = FIXED(t1 * c0 - t2 * s0);
	m->m[2][1] = FIXED(t1 * s0 + t2 * c0);
	t1 = m->m[1][2];
	t2 = m->m[2][2];
	m->m[1][2] = FIXED(t1 * c0 - t2 * s0);
	m->m[2][2] = FIXED(t1 * s0 + t2 * c0);

	return m;
}

// cc: ASPSX
MATRIX* RotMatrixY(int r, MATRIX* m)
{
	// correct Psy-Q implementation
	int s0 = rsin(r);
	int c0 = rcos(r);
	int t1, t2;
	t1 = m->m[0][0];
	t2 = m->m[2][0];
	m->m[0][0] = FIXED(t1 * c0 + t2 * s0);
	m->m[2][0] = FIXED(-t1 * s0 + t2 * c0);
	t1 = m->m[0][1];
	t2 = m->m[2][1];
	m->m[0][1] = FIXED(t1 * c0 + t2 * s0);
	m->m[2][1] = FIXED(-t1 * s0 + t2 * c0);
	t1 = m->m[0][2];
	t2 = m->m[2][2];
	m->m[0][2] = FIXED(t1 * c0 + t2 * s0);
	m->m[2][2] = FIXED(-t1 * s0 + t2 * c0);

	return m;
}

// cc: ASPSX
MATRIX* RotMatrixYXZ(SVECTOR* r, MATRIX* m)
{
	// correct Psy-Q implementation
	int c0, c1, c2;
	int s0, s1, s2;

	c0 = rcos(r->vx);
	c1 = rcos(r->vy);
	c2 = rcos(r->vz);
	s0 = rsin(r->vx);
	s1 = rsin(r->vy);
	s2 = rsin(r->vz);

	// Y-axis
	m->m[1][0] = FIXED(s2 * c0);
	m->m[1][1] = FIXED(c2 * c0);
	m->m[1][2] = -s0;

	// X-axis
	int x0 = FIXED(s1 * s0);
	m->m[0][0] = FIXED(c1 * c2) + FIXED(x0 * s2);
	m->m[0][1] = FIXED(x0 * c2) - FIXED(c1 * s2);
	m->m[0][2] = FIXED(s1 * c0);

	// Z-axis
	int z0 = FIXED(c1 * s0);
	m->m[2][1] = FIXED(s1 * s2) + FIXED(z0 * c2);
	m->m[2][0] = FIXED(z0 * s2) - FIXED(s1 * c2);
	m->m[2][2] = FIXED(c1 * c0);

	return m;
}

// cc: ASPSX
MATRIX* RotMatrixZ(int r, MATRIX* m)
{
	// correct Psy-Q implementation
	int s0 = rsin(r);
	int c0 = rcos(r);
	int t1, t2;
	t1 = m->m[0][0];
	t2 = m->m[1][0];
	m->m[0][0] = FIXED(t1 * c0 - t2 * s0);
	m->m[1][0] = FIXED(t1 * s0 + t2 * c0);
	t1 = m->m[0][1];
	t2 = m->m[1][1];
	m->m[0][1] = FIXED(t1 * c0 - t2 * s0);
	m->m[1][1] = FIXED(t1 * s0 + t2 * c0);
	t1 = m->m[0][2];
	t2 = m->m[1][2];
	m->m[0][2] = FIXED(t1 * c0 - t2 * s0);
	m->m[1][2] = FIXED(t1 * s0 + t2 * c0);

	return m;
}

// cc: ASPSX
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

// cc: ASPSX
int SetConf(unsigned int unk00, unsigned int unk01, unsigned int unk02)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: ASPSX
void SetDQA(int iDQA)
{
	CTC2(*(uint*)&iDQA, 27);
}

// cc: ASPSX
void SetDQB(int iDQB)
{
	CTC2(*(uint*)&iDQB, 28);
}

// cc: ASPSX
void SetFogNear(int a, int h)
{
	//Error division by 0
	assert(h != 0);
	int depthQ = -(((a << 2) + a) << 6);
	assert(h != -1 && depthQ != 0x8000);
	SetDQA(depthQ / h);
	SetDQB(20971520);
}

// cc: ASPSX
void SetFogNearFar(int a, int b, int h)
{
	if (b - a < 100)
		return;

	assert((b - a));
	assert((b - a) != -1 && (-a * b) != 32768);
	assert((b - a));
	assert((b - a) != -1 && (b << 12) != 32768);
	assert(h != 0);
	assert(h != -1 && (((-a * b) / (b - a)) << 8) != 32768);

	int dqa = (-a * b / (b - a) << 8) / h;

	SetDQA(MAX(MIN(dqa, 32767), -32767));
	SetDQB((b << 12) / (b - a) << 12);
}

// cc: ASPSX
void SetPsyXDebugMarker(DR_PSYX_DBGMARKER* p, const char* str)
{
	setlen(p, sizeof(DR_PSYX_DBGMARKER) / 4 - P_LEN);
	p->code = 0xB2000000;
	p->text = str;
}

// cc: ASPSX
void SetPsyXTexture(DR_PSYX_TEX* p, uint grTextureId, int width, int height)
{
	setlen(p, 2);
	p->code[0] = 0xB1000000 | grTextureId;
	p->code[1] = width | (height << 16);
}

// cc: ASPSX
unsigned long SetSp(unsigned long newsp)//(F)
{
	unsigned long old_sp = sp;
	sp = newsp;
	return old_sp;
}

// cc: ASPSX
int StartPAD()
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: ASPSX
int StoreImage2(RECT16* RECT16, u_int* p /* lain: was u_long* */)
{
	int result = StoreImage(RECT16, p);
	// GPU reset?

	return result;
}

// cc: ASPSX
void SwEnterCriticalSection()
{
	PSYX_UNIMPLEMENTED();
}

// cc: ASPSX
void SwExitCriticalSection()
{
	PSYX_UNIMPLEMENTED();
}

// cc: ASPSX
void SystemError(char unk00, int unk01)
{
	PSYX_UNIMPLEMENTED();
}

// cc: ASPSX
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

// cc: ASPSX
void _boot(void)
{
	PSYX_UNIMPLEMENTED();
}

// cc: ASPSX
unsigned int _card_chan(void)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: ASPSX
int _card_format(int chan)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: ASPSX
int _card_read(int chan, int block, unsigned char *buf)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: ASPSX
int _card_wait(int drv)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: ASPSX
void _eCdControlF_Pause()
{
	g_cdSpoolerSeekCmd = -1;
}

// cc: ASPSX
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

// cc: ASPSX
CdlDataCB _eCdDataCallback(CdlDataCB cb)
{
	CdlDataCB old = g_dataCallback;
	CD_LOCK_MUTEX();
	g_dataCallback = cb;
	CD_UNLOCK_MUTEX();
	return old;
}

// cc: ASPSX
void _eCdGetSector(char* dest, int count)
{
	count *= 4;

	assert(count <= SECTOR_SIZE * 4);
	assert(dest);

	memcpy(dest, g_cdSectorData.data, count);
	g_isCdSectorDataRead = 1;
}

// cc: ASPSX
CdlCB _eCdReadyCallback(CdlCB cb)
{
	CdlCB old = g_readyCallback;
	
	CD_LOCK_MUTEX();
	g_readyCallback = cb;
	CD_UNLOCK_MUTEX();

	return old;
}

// cc: ASPSX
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

// cc: ASPSX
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

// cc: ASPSX
int _get_errno(void)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: ASPSX
int cd(char* unk00)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: ASPSX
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

// cc: ASPSX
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

// cc: ASPSX
int rename(char* unk00, char* unk01)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: ASPSX
int undelete(char* unk00)
{
	PSYX_UNIMPLEMENTED();
	return 0;
}

// cc: ASPSX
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

// cc: ASPSX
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

// cc: ASPSX
int vftell(VFILE* _Stream)
{
	if (_Stream->fp)
		return ftell(_Stream->fp);

	return _Stream->curPtr - _Stream->basePtr;
}
