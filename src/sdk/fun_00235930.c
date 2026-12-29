// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"

/* The output callback: writes one character, counts it against *size, returns how many characters it wrote. */
typedef s32 (*PutCharacter)(void *context, u32 *size, s32 character);

s64 func_002358A0(u64 bits);
s32 _PrintfToCallback(PutCharacter out, void *context, u32 *size, const char *format, ...);

/* Writes value as 0.<digits>e<exponent>, returns the count out reported. */
s32 func_00235930(PutCharacter out, void *context, u32 *size, double value)
{
    s32 count = 0;
    s32 exponent = 0;
    s64 digits;

    if (*size == 0)
        return 0;
    if (value < 0.0) {
        count = 1;
        value = 0.0 - value;
        out(context, size, '-');
        --*size;
    }
    if (value < 0.1) {
        while (value < 0.1) {
            exponent--;
            value *= 10.0;
        }
    } else if (value >= 1.0) {
        while (value >= 1.0) {
            exponent++;
            value /= 10.0;
        }
    }
    digits = func_002358A0((u64)(value * 1000000.0));
    count += _PrintfToCallback(out, context, size, "0.%d", digits);
    if (exponent >= 0)
        count += _PrintfToCallback(out, context, size, "e+%d", exponent);
    else
        count += _PrintfToCallback(out, context, size, "e%d", exponent);
    return count;
}
