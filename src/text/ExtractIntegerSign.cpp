#include "sly2.h"
#include "tft.h"

// Widens the argument to 64 bits; for d and i, makes a negative one positive in place. Tells whether it was negative.
extern "C" int ExtractIntegerSign(TFT *format, u64 *argument)
{
    int negative = 0;
    switch (format->cbArg) {
    case FORMAT_LENGTH_INT:
        ((int *)argument)[1] = 0;
        break;
    case FORMAT_LENGTH_SHORT:
        *argument = *(unsigned short *)argument;
        break;
    case FORMAT_LENGTH_LONG:
        break;
    }
    if (format->chType == 'd' || format->chType == 'i') {
        switch (format->cbArg) {
        case FORMAT_LENGTH_INT: {
            int value = *(int *)argument;
            if (value < 0) {
                *(int *)argument = -value;
                negative = 1;
            }
            break;
        }
        case FORMAT_LENGTH_SHORT: {
            short value = *(short *)argument;
            if (value < 0) {
                *(unsigned short *)argument = -*(unsigned short *)argument;
                negative = 1;
            }
            break;
        }
        case FORMAT_LENGTH_LONG: {
            s64 value = (s64)*argument;
            if (value < 0) {
                *argument = (u64)-value;
                negative = 1;
            }
            break;
        }
        }
    }
    return negative;
}
