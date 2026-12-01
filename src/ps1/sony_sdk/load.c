/* load: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: gcc 2.7.2
void CdReadCompleteCallback(unsigned char intr, unsigned char *result) {
  if (intr == 2) {
    g_nCdReadInFlight = 0;
    g_nCdStallWatchdogTicks = 0;
    g_nCdStallTimeoutTicks = 0;
  } else {
    CdControl(CdlSetloc, &g_abCdlLocScratch, 0);
    CdRead(g_nCdReadSectorCount, g_pCdReadDstBuffer, CdlModeSpeed);
  }
}

// cc: gcc 2.7.2
void CdReadSyncSectors(int lbaBase, void *dst, int size, int offset,
                       int stallTicks) {
  unsigned char mode[4];
  byte *loc;
  int pos;
  int sectors;
  int *flag;
  int *inflight;
  int idle;

  inflight = &g_nCdReadInFlight;
  idle = 2;
  mode[0] = CdlModeSpeed;
  for (;;) {
    if (*inflight == 0 && CallCdSync(1, 0) == idle &&
        (g_dwMusicStreamStatus & MUSIC_ST_IDLE)) {
      break;
    }
    RestartStalledCdRead();
    TickActiveSoundVoices();
    TickCdMusicStream();
  }

  CdControl(CdlSetmode, mode, 0);
  g_nCdStallTimeoutTicks = stallTicks;
  g_nCdStallWatchdogTicks = 0;

  pos = lbaBase + offset / CD_SECTOR_BYTES;
  loc = g_abCdlLocScratchBlock;
  CdIntToPos(pos, loc);
  CdControl(CdlSetloc, loc, 0);

  sectors = (size + CD_SECTOR_BYTES - 1) / CD_SECTOR_BYTES;
  g_nCdReadSectorCount = sectors;
  g_pCdReadDstBuffer = dst;
  g_nCdReadInFlight = 1;
  CdRead(sectors, dst, CdlModeSpeed);

  flag = (int *)(loc + 0x20); /* g_nCdReadInFlight */
  for (;;) {
    if (*flag == 0 && CallCdSync(1, 0) == 2) {
      break;
    }
    RestartStalledCdRead();
  }
}
