/* libc: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: mwcps2-3.0-011126 -O3,p -inline on -Cpp_exceptions off -lang=c++
s32 close(void) {
    return -1;
}

// cc: mwcps2-3.0-011126 -O3,p -inline on -Cpp_exceptions off -lang=c++
s32 getpid(void) {
    return 1;
}

// cc: mwcps2-3.0-011126 -O3,p -inline on -Cpp_exceptions off -lang=c++
s32 isatty(void) {
    return 1;
}

// cc: mwcps2-3.0-011126 -O3,p -inline on -Cpp_exceptions off -lang=c++
s32 lseek(void) {
    return -1;
}

// cc: ee-gcc2.95.2-273a -x c++ -O2 -g3
/*
Decompilation failure in function strchr:

Unable to determine jump table for jr instruction at asm.s line 12.

There must be a read of a variable before the instruction
which has a name starting with with "jtbl"/"jpt_"/"lbl_"/"jumptable_".
*/

char *strchr(const char *str, int ch)
{
    while(*str != '\0')
    {
        if(*str == ch)
        {
            return (char *)str;
        }
        str++;
    }
    return (char *)nullptr;
}

// cc: ee-gcc2.95.2-273a -x c++ -O2 -G0
/*
Decompilation failure in function strcpy:

Unable to determine jump table for jr instruction at asm.s line 21.

There must be a read of a variable before the instruction
which has a name starting with with "jtbl"/"jpt_"/"lbl_"/"jumptable_".
*/

extern "C" uint strlen(const char *pchz);
void CopyAb(void *a1, void *a2, unsigned int a3);

char *strcpy(char *dst, char *src)
{
    CopyAb(dst, src, strlen(src) + 1);
    return dst;
}

// cc: ee-gcc2.95.2-273a -x c++ -O2 -G0
/*
Decompilation failure in function strlen:

Unable to determine jump table for jr instruction at asm.s line 18.

There must be a read of a variable before the instruction
which has a name starting with with "jtbl"/"jpt_"/"lbl_"/"jumptable_".
*/

uint strlen(char *pchz)
{
    uint len = 0;
    
    while(*pchz != '\0') {
        pchz++;
        len++;
    }
    
    return len;
}

// cc: iop-gcc2.8.1 -O2
typedef unsigned int size_t;

// IOPBOOT 1.10A strlen
size_t strlen(const char *s)
{
    size_t len = 0;

    if(s == NULL)
        return len;
    
    while (*s++ != '\0')
        len++;

    return len;
}

// cc: ee-gcc2.95.2-273a -x c++ -O2 -G0
struct OSTRM
{
    uchar *m_abDest;
    int m_cbDest;
    int m_ibCur;
    int m_fd;
    int m_cbWritten;
    int m_cbBuffered;
    uchar m_abBuffered[1024];

    OSTRM(int fd);
    OSTRM(void *abDest, int cbDest);
    ~OSTRM();

    int CbWrite(void *ab, int cb);
    void Flush();
};

int CchOstrmPrintf(OSTRM *postrm, char *pchzFormat, char *val);

int vprintf(char *arg0, char *arg1)
{
    OSTRM ostrm = OSTRM(-1);
    return CchOstrmPrintf(&ostrm, arg0, arg1);
}
