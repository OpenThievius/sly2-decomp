#include "types.h"
extern "C" {
// Reads an optional '-' and decimal digits, stores the number and gives the count of characters read.
s32 CchParsePchzInt__FPcPi(u8 *text, s32 *result) {
    u8 *cursor = text;
    s32 value = 0;
    s32 sign = ((*cursor ^ '-') == 0) ? -1 : 1;
    s32 length = 0;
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
