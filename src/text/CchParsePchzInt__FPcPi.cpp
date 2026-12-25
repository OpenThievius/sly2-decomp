#include "types.h"
extern "C" {
// Reads an optional '-' and decimal digits, stores the number and gives the count of characters read.
s32 CchParsePchzInt__FPcPi(u8 *text, s32 *result) {
    s32 sign;
    s32 value;
    s32 length;
    u8 *cursor;

    cursor = text;
    value = 0;
    sign = ((*cursor ^ '-') == 0) ? -1 : 1;
    length = 0;
    if (sign == -1) {
        cursor += 1;
        length = 1;
    }
    if ((unsigned)(*cursor - '0') < 10U) {
        do {
            length += 1;
            value = value * 10 + (*cursor++ - '0');
        } while ((unsigned)(*cursor - '0') < 10U);
    }
    *result = value * sign;
    return length;
}
}
