// SPDX-License-Identifier: GPL-3.0-or-later
#include "softfloat.h"
extern "C" {
extern void func_0023D468(double *, UNPACKEDDOUBLE *);
extern double func_0023D338(UNPACKEDDOUBLE *);
extern UNPACKEDDOUBLE B_00450230;
static inline int iszero(UNPACKEDDOUBLE *p) { return p->kind == 2; }
static inline int isnan(UNPACKEDDOUBLE *p) { return p->kind < 2; }
static inline int isinf(UNPACKEDDOUBLE *p) { return p->kind == 4; }
static inline UNPACKEDDOUBLE *fpmulParts(UNPACKEDDOUBLE *a, UNPACKEDDOUBLE *b, UNPACKEDDOUBLE *tmp) {
    u64 low = 0;
    u64 high = 0;
    if (isnan(a)) {
        a->sign = a->sign != b->sign;
        return a;
    }
    if (isnan(b)) {
        b->sign = a->sign != b->sign;
        return b;
    }
    if (isinf(a)) {
        if (iszero(b))
            return &B_00450230;
        a->sign = a->sign != b->sign;
        return a;
    }
    if (isinf(b)) {
        if (iszero(a))
            return &B_00450230;
        b->sign = a->sign != b->sign;
        return b;
    }
    if (iszero(a)) {
        a->sign = a->sign != b->sign;
        return a;
    }
    if (iszero(b)) {
        b->sign = a->sign != b->sign;
        return b;
    }
    {
        u64 nl = a->fraction.ll & 0xffffffff;
        u64 nh = a->fraction.ll >> 32;
        u64 ml = b->fraction.ll & 0xffffffff;
        u64 mh = b->fraction.ll >> 32;
        u64 partialLowLow = ml * nl;
        u64 partialHighLow = mh * nl;
        u64 partialLowHigh = ml * nh;
        u64 partialHighHigh = mh * nh;
        u64 result2 = 0;
        u64 result0 = 0;
        u64 middle = partialHighLow + partialLowHigh;
        if (middle < partialHighLow)
            result2 += (u64)1 << 32;
        partialHighLow = (middle << 32) & 0xffffffff00000000ULL;
        result0 = partialLowLow + partialHighLow;
        if (result0 < partialLowLow)
            result2++;
        result2 += ((middle >> 32) & 0xffffffff) + partialHighHigh;
        high = result2;
        low = result0;
    }
    tmp->exponent = a->exponent + b->exponent + 4;
    tmp->sign = a->sign != b->sign;
    while (high >= 0x2000000000000000ULL) {
        tmp->exponent++;
        if (high & 1) {
            low >>= 1;
            low |= 0x8000000000000000ULL;
        }
        high >>= 1;
    }
    while (high < 0x1000000000000000ULL) {
        tmp->exponent--;
        high <<= 1;
        if (low & 0x8000000000000000ULL)
            high |= 1;
        low <<= 1;
    }
    if ((high & 0xFF) == 0x80) {
        if (high & 0x100)
            high += 0x80;
        else if (low)
            high += 0x80;
    }
    tmp->fraction.ll = high;
    tmp->kind = 3;
    return tmp;
}
double __muldf3(double a, double b) {
    UNPACKEDDOUBLE x, y, z;
    func_0023D468(&a, &x);
    func_0023D468(&b, &y);
    return func_0023D338(fpmulParts(&x, &y, &z));
}
}
