// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
typedef s32 (*PutCharacter)(void *, u32 *, s32);
extern "C" {
s32 dpcmp(f64, f64);
f64 __subdf3(f64, f64);
f64 __muldf3(f64, f64);
f64 func_0023DAB0(f64, f64);
u64 __fixunsdfdi(f64);
s64 func_002358A0(u64);
s32 func_002368C8(PutCharacter, void *, u32 *, const char *, ...);
extern const f64 RO_002AA828, RO_002AA830, RO_002AA838;
extern const char RO_002AA810[], RO_002AA818[], RO_002AA820[];
}
extern "C" s32 func_00235930(PutCharacter out, void *context, u32 *size, f64 value)
{
    s32 count = 0;
    s32 exponent = 0;
    if (*size == 0)
        return 0;
    if (dpcmp(value, 0.0) < 0) {
        value = __subdf3(0.0, value);
        out(context, size, '-');
        --*size;
        count = 1;
    }
    if (dpcmp(value, RO_002AA828) < 0) {
        while (dpcmp(value, RO_002AA830) < 0) {
            --exponent;
            value = __muldf3(value, 10.0);
        }
    } else if (dpcmp(value, 1.0) >= 0) {
        do {
            ++exponent;
            value = func_0023DAB0(value, 10.0);
        } while (dpcmp(value, 1.0) >= 0);
    }
    s32 digits = (s32)func_002358A0(__fixunsdfdi(__muldf3(value, RO_002AA838)));
    count += func_002368C8(out, context, size, RO_002AA810, digits);
    if (exponent < 0)
        count += func_002368C8(out, context, size, RO_002AA820, exponent);
    else
        count += func_002368C8(out, context, size, RO_002AA818, exponent);
    return count;
}
