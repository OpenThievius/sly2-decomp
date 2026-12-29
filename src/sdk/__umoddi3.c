/* SPDX-License-Identifier: GPL-3.0-or-later */
/* 0x2AB118 (this object's copy): bit length of every byte value (0 for 0, 8 for 0x80 and up). */
extern const unsigned char RO_002AB118[256];
#define BIT_LENGTH_TABLE RO_002AB118
#include "udivmod.h"

u64 __umoddi3(u64 numerator, u64 denominator) {
    u64 remainder;
    DivideWithRemainder(numerator, denominator, &remainder);
    return remainder;
}
