/* misc: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: mwcps2-3.0b52-030722 -O0,p -sdatathreshold 128 -str readonly -sym on
int zlib_Decompress(void* srcBuff, int srcSize, void* dstBuff, int dstSize) {
    zlib.info.next_in = srcBuff;
    zlib.info.avail_in = srcSize;
    zlib.info.next_out = dstBuff;
    zlib.info.avail_out = dstSize;
    zlib.state = 0;
    
    if (inflateInit_(&zlib.info, ZLIB_VERSION, 0x48) != 0) {
        return 0;
    }

    while (1) {
        zlib.state = inflate(&zlib.info, 0);

        if (zlib.state == 1) {
            break;
        }

        if (zlib.state == 0) {
            continue;
        } else {
            return 0;
        }
    }

    if (inflateEnd(&zlib.info) != 0) {
        return 0;
    }

    return zlib.info.total_out;
}

// cc: mwcps2-3.0b52-030722 -O0,p -sdatathreshold 128 -str readonly -sym on
void zlib_Free(void* opaque, void* adrs) {
    opaque = opaque;
    mmFree(&zlib.mobj, (unsigned char*)adrs);
}

// cc: mwcps2-3.0b52-030722 -O0,p -sdatathreshold 128 -str readonly -sym on
void zlib_Initialize(void* tempAdrs, int tempSize) {
    if (tempAdrs == NULL) {
        while (1) {}
    }
    
    mmHeapInitialize(
        &zlib.mobj, 
        tempAdrs, 
        tempSize, 
        0x10, 
        "- for zlib -"
    );
    
    zlib.info.zalloc = zlib_Malloc;
    zlib.info.zfree = zlib_Free;
    zlib.info.opaque = NULL;
}

// cc: mwcps2-3.0b52-030722 -O0,p -sdatathreshold 128 -str readonly -sym on
void* zlib_Malloc(void* opaque, unsigned int items, unsigned int size) {
    opaque = opaque;
    return mmAlloc(&zlib.mobj, size * items, 0);
}
