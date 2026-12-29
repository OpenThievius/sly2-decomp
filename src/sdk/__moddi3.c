/* SPDX-License-Identifier: GPL-3.0-or-later */
/* 0x2AAF18 (this object's copy): bit length of every byte value (0 for 0, 8 for 0x80 and up). */
extern const unsigned char RO_002AAF18[256];
#define BIT_LENGTH_TABLE RO_002AAF18
#include "udivmod.h"

/* Two's complement of a doubleword, one word at a time. */
static inline s64 NegateDoubleword(s64 value) {
    WORD64 valueWord;
    WORD64 result;
    valueWord.whole = value;
    result.half.low = -valueWord.half.low;
    result.half.high = -valueWord.half.high - ((u32)result.half.low > 0);
    return result.whole;
}

s64 __moddi3(s64 numerator, s64 denominator) {
    s64 negative = 0;
    WORD64 numeratorWord;
    WORD64 denominatorWord;
    s64 remainder;

    numeratorWord.whole = numerator;
    denominatorWord.whole = denominator;
    if (numeratorWord.half.high < 0) {
        negative = ~negative;
        numeratorWord.whole = NegateDoubleword(numeratorWord.whole);
    }
    if (denominatorWord.half.high < 0) {
        denominatorWord.whole = NegateDoubleword(denominatorWord.whole);
    }
    DivideWithRemainder(numeratorWord.whole, denominatorWord.whole, (u64 *)&remainder);
    if (negative) {
        remainder = NegateDoubleword(remainder);
    }
    return remainder;
}
