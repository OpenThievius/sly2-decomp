#include "m2c_macros.h"

// The radix a conversion letter writes an integer in.
extern "C" s32 GetConversionRadix(s32 conversion) {
    switch (conversion & 0xFF) {
    case 'd':
    case 'i':
    case 'u':
        return 10;
    case 'B':
    case 'b':
        return 2;
    case 'o':
        return 8;
    case 'x':
        return 16;
    default:
        return 10;
    }
}
