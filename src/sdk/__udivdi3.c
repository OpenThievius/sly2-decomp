/* SPDX-License-Identifier: GPL-3.0-or-later */
/* 0x2AB018 (this object's copy): bit length of every byte value (0 for 0, 8 for 0x80 and up). */
extern const unsigned char RO_002AB018[256];
#define BIT_LENGTH_TABLE RO_002AB018
#include "udivmod.h"

u64 __udivdi3(u64 numerator, u64 denominator) {
    return DivideWithRemainder(numerator, denominator, (u64 *)0);
}
