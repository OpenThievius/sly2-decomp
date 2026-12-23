/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "ps2inline.h"

typedef union {
    u64 whole;
    struct {
        u32 low;
        s32 high;
    } half;
} Word64;

/* 64-bit product: the full product of the low words, plus the two cross products in the high word. */
s64 __muldi3(s64 left, s64 right)
{
    Word64 leftWord, rightWord, result;
    u32 productHigh, productLow;
    leftWord.whole = left;
    rightWord.whole = right;
    MultiplyUnsignedWide(leftWord.half.low, rightWord.half.low, &productHigh, &productLow);
    result.half.low = productLow;
    result.half.high = productHigh;
    result.half.high += leftWord.half.low * (u32)rightWord.half.high + (u32)leftWord.half.high * rightWord.half.low;
    return result.whole;
}
