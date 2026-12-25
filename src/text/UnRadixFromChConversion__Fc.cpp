#include "m2c_macros.h"

// The radix a conversion letter writes an integer in.
s32 UnRadixFromChConversion__Fc(s32 conversion) {
    s32 letter;

    letter = conversion & 0xFF;
    switch (letter) {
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
