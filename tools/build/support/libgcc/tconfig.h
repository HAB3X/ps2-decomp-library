/* Target configuration for building libgcc2.c the way Sony's EE toolchain did: 32-bit words (so the 64-bit helpers
   such as __moddi3 and __fixdfdi exist), 64-bit long, little-endian MIPS, IEEE floats. Written for this collection;
   GCC generates the real one at build time. */
#ifndef PS2LIB_TCONFIG_H
#define PS2LIB_TCONFIG_H
#define BITS_PER_UNIT 8
#define BITS_PER_WORD 32
#define UNITS_PER_WORD 4
#define MIN_UNITS_PER_WORD 4
#define CHAR_TYPE_SIZE 8
#define SHORT_TYPE_SIZE 16
#define INT_TYPE_SIZE 32
#define LONG_TYPE_SIZE 64
#define LONG_LONG_TYPE_SIZE 64
#define FLOAT_TYPE_SIZE 32
#define DOUBLE_TYPE_SIZE 64
#define LONG_DOUBLE_TYPE_SIZE 64
#define BYTES_BIG_ENDIAN 0
#define WORDS_BIG_ENDIAN 0
#define LIBGCC2_WORDS_BIG_ENDIAN 0
#define FLOAT_WORDS_BIG_ENDIAN 0
#define UNKNOWN_FLOAT_FORMAT 0
#define IEEE_FLOAT_FORMAT 1
#define TARGET_FLOAT_FORMAT IEEE_FLOAT_FORMAT
#define HOST_FLOAT_FORMAT IEEE_FLOAT_FORMAT
#define HOST_BITS_PER_CHAR 8
#define HOST_BITS_PER_SHORT 16
#define HOST_BITS_PER_INT 32
#define HOST_BITS_PER_LONG 64
#define HOST_BITS_PER_LONGLONG 64
#define HOST_WIDE_INT long
#define HOST_BITS_PER_WIDE_INT 64
#define FIRST_PSEUDO_REGISTER 64
#define inhibit_libc
#include "gansidecl.h"   /* PROTO and friends, which GCC's generated config pulls in */
#endif
