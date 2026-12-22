// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"

/* __ieee754_sqrt: the square root of a double, one result bit at a time (integer arithmetic on the two words), rounded to nearest. */

typedef union {
    double value;
    struct { u32 lsw; u32 msw; } parts;
} DoubleWords;

#define EXTRACT_WORDS(high, low, d) do { DoubleWords words; words.value = (d); (high) = words.parts.msw; (low) = words.parts.lsw; } while (0)
#define INSERT_WORDS(d, high, low) do { DoubleWords words; words.parts.msw = (high); words.parts.lsw = (low); (d) = words.value; } while (0)

static const double one = 1.0;
static const double tiny = 1.0e-300;

extern "C" double __ieee754_sqrt(double x)
{
    double root;
    s32 sign = (s32)0x80000000;
    u32 bit, trialLow, sumLow, rootLow, low;
    s32 high, sumHigh, rootHigh, exponent, trialHigh, shift;

    EXTRACT_WORDS(high, low, x);

    if ((high & 0x7FF00000) == 0x7FF00000)
        return x * x + x;
    if (high <= 0) {
        if (((high & ~sign) | low) == 0)
            return x;
        else if (high < 0)
            return (x - x) / (x - x);
    }
    exponent = high >> 20;
    if (exponent == 0) {
        while (high == 0) {
            exponent -= 21;
            high |= low >> 11;
            low <<= 21;
        }
        for (shift = 0; (high & 0x00100000) == 0; shift++)
            high <<= 1;
        exponent -= shift - 1;
        high |= low >> (32 - shift);
        low <<= shift;
    }
    exponent -= 1023;
    high = (high & 0x000FFFFF) | 0x00100000;
    if (exponent & 1) {
        high += high + ((low & sign) >> 31);
        low += low;
    }
    exponent >>= 1;

    high += high + ((low & sign) >> 31);
    low += low;
    rootHigh = rootLow = sumHigh = sumLow = 0;
    bit = 0x00200000;
    while (bit != 0) {
        trialHigh = sumHigh + bit;
        if (trialHigh <= high) {
            sumHigh = trialHigh + bit;
            high -= trialHigh;
            rootHigh += bit;
        }
        high += high + ((low & sign) >> 31);
        low += low;
        bit >>= 1;
    }

    bit = sign;
    while (bit != 0) {
        trialLow = sumLow + bit;
        trialHigh = sumHigh;
        if (trialHigh < high || (trialHigh == high && trialLow <= low)) {
            sumLow = trialLow + bit;
            if ((trialLow & sign) == sign && (sumLow & sign) == 0)
                sumHigh += 1;
            high -= trialHigh;
            if (low < trialLow)
                high -= 1;
            low -= trialLow;
            rootLow += bit;
        }
        high += high + ((low & sign) >> 31);
        low += low;
        bit >>= 1;
    }

    if ((high | low) != 0) {
        root = one - tiny;
        if (root >= one) {
            root = one + tiny;
            if (rootLow == 0xFFFFFFFF) {
                rootLow = 0;
                rootHigh += 1;
            } else if (root > one) {
                if (rootLow == 0xFFFFFFFE)
                    rootHigh += 1;
                rootLow += 2;
            } else {
                rootLow += rootLow & 1;
            }
        }
    }
    high = (rootHigh >> 1) + 0x3FE00000;
    low = rootLow >> 1;
    if ((rootHigh & 1) == 1)
        low |= sign;
    high += exponent << 20;
    INSERT_WORDS(root, high, low);
    return root;
}
