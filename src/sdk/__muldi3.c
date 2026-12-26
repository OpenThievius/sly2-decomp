/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "ps2inline.h"
#include "word64.h"

/* 64-bit product: the full product of the low words, plus the two cross products in the high word. */
s64 __muldi3(s64 left, s64 right)
{
    WORD64 leftWord, rightWord, result;
    u32 productHigh, productLow;
    leftWord.whole = left;
    rightWord.whole = right;
    MultiplyUnsignedWide(leftWord.half.low, rightWord.half.low, &productHigh, &productLow);
    result.half.low = productLow;
    result.half.high = productHigh;
    result.half.high += leftWord.half.low * (u32)rightWord.half.high + (u32)leftWord.half.high * rightWord.half.low;
    return result.whole;
}
