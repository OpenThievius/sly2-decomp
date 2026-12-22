/* SPDX-License-Identifier: GPL-3.0-or-later */
/* source:gcc fp-bit.c (public GCC sources, GPL): the wording is close to it, the forms were known from it (ruled 2026-12-22) */

#include "types.h"

extern "C" {
typedef struct SoftFloatNumber {
    u32 kind;
    u32 sign;
    s32 exponent;
    u64 fraction;
} SoftFloatNumber;

extern SoftFloatNumber B_00450230;

/* the hidden leading bit of a normal fraction, and the bit above it that a carry sets */
#define IMPLICIT_ONE (1ULL << 60)
#define IMPLICIT_TWO (1ULL << 61)

static inline int iszero(SoftFloatNumber *number) { return number->kind == 2; }
static inline int isnan(SoftFloatNumber *number) { return number->kind < 2; }
static inline int isinf(SoftFloatNumber *number) { return number->kind == 4; }

SoftFloatNumber *func_0023D508(SoftFloatNumber *first, SoftFloatNumber *second, SoftFloatNumber *result)
{
    int firstExponent;
    int secondExponent;
    int difference;
    s64 signedFraction;
    u64 firstFraction;
    u64 secondFraction;

    if (isnan(first))
        return first;
    if (isnan(second))
        return second;
    if (isinf(first)) {
        if (isinf(second) && first->sign != second->sign)
            return &B_00450230;
        return first;
    }
    if (isinf(second))
        return second;
    if (iszero(second)) {
        if (iszero(first)) {
            *result = *first;
            result->sign = first->sign & second->sign;
            return result;
        }
        return first;
    }
    if (iszero(first))
        return second;
    firstExponent = first->exponent;
    secondExponent = second->exponent;
    firstFraction = first->fraction;
    difference = firstExponent - secondExponent;
    secondFraction = second->fraction;
    if (difference < 0)
        difference = -difference;
    if (difference < 0x40) {
        while (secondExponent < firstExponent) {
            secondExponent++;
            secondFraction = (secondFraction & 1) | (secondFraction >> 1);
        }
        while (firstExponent < secondExponent) {
            firstFraction = (firstFraction & 1) | (firstFraction >> 1);
            firstExponent++;
        }
    } else if (secondExponent < firstExponent) {
        secondFraction = 0;
    } else {
        firstExponent = secondExponent;
        firstFraction = 0;
    }
    if (first->sign != second->sign) {
        if (first->sign)
            signedFraction = -firstFraction + secondFraction;
        else
            signedFraction = firstFraction - secondFraction;
        if (signedFraction >= 0) {
            result->sign = 0;
            result->exponent = firstExponent;
            result->fraction = signedFraction;
        } else {
            result->sign = 1;
            result->exponent = firstExponent;
            result->fraction = -signedFraction;
        }
        while (result->fraction < IMPLICIT_ONE && result->fraction) {
            result->fraction <<= 1;
            result->exponent--;
        }
    } else {
        result->sign = first->sign;
        result->exponent = firstExponent;
        result->fraction = firstFraction + secondFraction;
    }
    result->kind = 3;
    if (result->fraction >= IMPLICIT_TWO) {
        result->fraction = (result->fraction & 1) | (result->fraction >> 1);
        result->exponent++;
    }
    return result;
}
}
