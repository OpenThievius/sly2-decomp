/* SPDX-License-Identifier: GPL-3.0-or-later */
/* A floating-point number taken apart by the soft-float routines of the SDK range: __unpack_d (double) and __unpack_f (float)
   unpack one, __pack_d and __pack_f pack it again, the arithmetic between works on these. The two 32-bit halves of a double's
   fraction are read by __unpack_d and __pack_d. C and C++. */
#ifndef SLY2_SOFTFLOAT_H
#define SLY2_SOFTFLOAT_H
#include "types.h"

typedef struct UNPACKEDDOUBLE {
    /* 0x00 */ u32 kind; /* 0 signalling NaN, 1 quiet NaN, 2 zero, 3 finite, 4 infinity */
    /* 0x04 */ u32 sign;
    /* 0x08 */ s32 exponent; /* unbiased */
    /* 0x10 */ union {
        u64 ll;
        u32 l[2];
    } fraction;
} UNPACKEDDOUBLE;

typedef struct UNPACKEDFLOAT {
    /* 0x0 */ u32 kind; /* as UNPACKEDDOUBLE's */
    /* 0x4 */ u32 sign;
    /* 0x8 */ s32 exponent;
    /* 0xC */ u32 fraction;
} UNPACKEDFLOAT;

#if defined(__mips__)
typedef char check_UNPACKEDDOUBLE_size[(sizeof(UNPACKEDDOUBLE) == 0x18) ? 1 : -1];
typedef char check_UNPACKEDFLOAT_size[(sizeof(UNPACKEDFLOAT) == 0x10) ? 1 : -1];
#endif
#endif
