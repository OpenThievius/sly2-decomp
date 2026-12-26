/* SPDX-License-Identifier: GPL-3.0-or-later */
/* source:gcc fp-bit.c (public GCC sources, GPL): the wording is close to it, the forms were known from it (ruled 2026-12-22) */

#include "types.h"
#include "softfloat.h"

extern "C" {

extern UNPACKEDDOUBLE B_00450230;

/* the hidden leading bit of a normal fraction, and the bit above it that a carry sets */
#define IMPLICIT_ONE (1ULL << 60)
#define IMPLICIT_TWO (1ULL << 61)

static inline int iszero(UNPACKEDDOUBLE *number) { return number->kind == 2; }
static inline int isnan(UNPACKEDDOUBLE *number) { return number->kind < 2; }
static inline int isinf(UNPACKEDDOUBLE *number) { return number->kind == 4; }

UNPACKEDDOUBLE *func_0023D508(UNPACKEDDOUBLE *first, UNPACKEDDOUBLE *second, UNPACKEDDOUBLE *result)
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
    firstFraction = first->fraction.ll;
    difference = firstExponent - secondExponent;
    secondFraction = second->fraction.ll;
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
            result->fraction.ll = signedFraction;
        } else {
            result->sign = 1;
            result->exponent = firstExponent;
            result->fraction.ll = -signedFraction;
        }
        while (result->fraction.ll < IMPLICIT_ONE && result->fraction.ll) {
            result->fraction.ll <<= 1;
            result->exponent--;
        }
    } else {
        result->sign = first->sign;
        result->exponent = firstExponent;
        result->fraction.ll = firstFraction + secondFraction;
    }
    result->kind = 3;
    if (result->fraction.ll >= IMPLICIT_TWO) {
        result->fraction.ll = (result->fraction.ll & 1) | (result->fraction.ll >> 1);
        result->exponent++;
    }
    return result;
}
}
