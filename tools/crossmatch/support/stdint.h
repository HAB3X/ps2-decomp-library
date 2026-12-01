/* C99 fixed-width types for Sony's ee-gcc 2.9x, whose C library predates <stdint.h>. Searched after the decomp's
   own headers (-idirafter), so a decomp's own stdint.h wins. EE: int 32-bit, long 64-bit, pointers 32-bit. */
#ifndef CROSSMATCH_STDINT_H
#define CROSSMATCH_STDINT_H
typedef signed char int8_t;
typedef unsigned char uint8_t;
typedef short int16_t;
typedef unsigned short uint16_t;
typedef int int32_t;
typedef unsigned int uint32_t;
typedef long int64_t;
typedef unsigned long uint64_t;
typedef int intptr_t;
typedef unsigned int uintptr_t;
#endif
