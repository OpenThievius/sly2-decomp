/* SPDX-License-Identifier: GPL-3.0-or-later */
/* A 64-bit integer and its two 32-bit halves, as the compiler's 64-bit multiply and divide routines split it (__muldi3, __divdi3, __moddi3,
   __udivdi3). C and C++. */
#ifndef SLY2_WORD64_H
#define SLY2_WORD64_H
#include "types.h"

typedef union WORD64 {
    u64 whole;
    struct {
        s32 low;
        s32 high;
    } half;
} WORD64;
#endif
