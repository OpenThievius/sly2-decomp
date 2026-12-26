// SPDX-License-Identifier: GPL-3.0-or-later
#include "softfloat.h"
extern "C" {
extern void func_0023D468(double *, UNPACKEDDOUBLE *);
extern double func_0023D338(UNPACKEDDOUBLE *);
extern UNPACKEDDOUBLE B_00450230;
static inline int iszero(UNPACKEDDOUBLE *p) { return p->kind == 2; }
static inline int isnan(UNPACKEDDOUBLE *p) { return p->kind < 2; }
static inline int isinf(UNPACKEDDOUBLE *p) { return p->kind == 4; }
static inline UNPACKEDDOUBLE *fpdivParts(UNPACKEDDOUBLE *a, UNPACKEDDOUBLE *b) {
    u64 numerator, denominator, quotient, bit;
    if (isnan(a))
        return a;
    if (isnan(b))
        return b;
    a->sign ^= b->sign;
    if (isinf(a) || iszero(a)) {
        if (a->kind == b->kind)
            return &B_00450230;
        return a;
    }
    if (isinf(b)) {
        a->fraction.ll = 0;
        a->exponent = 0;
        return a;
    }
    if (iszero(b)) {
        a->kind = 4;
        return a;
    }
    a->exponent -= b->exponent;
    numerator = a->fraction.ll;
    denominator = b->fraction.ll;
    if (numerator < denominator) {
        numerator *= 2;
        a->exponent--;
    }
    bit = (u64)1 << 60;
    quotient = 0;
    while (bit) {
        if (numerator >= denominator) {
            quotient |= bit;
            numerator -= denominator;
        }
        bit >>= 1;
        numerator *= 2;
    }
    if ((quotient & 0xFF) == 0x80) {
        if (quotient & 0x100)
            quotient += 0x80;
        else if (numerator)
            quotient += 0x80;
    }
    a->fraction.ll = quotient;
    return a;
}
double __divdf3(double a, double b) {
    UNPACKEDDOUBLE x, y;
    func_0023D468(&a, &x);
    func_0023D468(&b, &y);
    return func_0023D338(fpdivParts(&x, &y));
}
}
