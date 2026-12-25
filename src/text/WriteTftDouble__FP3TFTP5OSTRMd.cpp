// SPDX-License-Identifier: GPL-3.0-or-later
#include "tft.h"
#define FLOAT_TEXT_SIZE 0x1C0
#define FLOAT_DIGITS_SIZE 0x1B5
#define DEFAULT_PRECISION 6

struct OSTRM {
    int CbWrite(void *bytes, int byteCount);
};
extern "C" {
int CchAchFromDouble__FPciP3TFTd(char *buffer, int size, TFT *format, double value);
void UpperizePchz__FPc(char *text);
int strlen(const char *);
extern unsigned short RO_002A9460; // "-"
extern unsigned short RO_002A9468; // "+"
extern unsigned short RO_002A9470; // " "
}

// Writes a float conversion: the padding, the sign, the zero padding and the digits (6 decimals by default).
void WriteTftDouble__FP3TFTP5OSTRMd(TFT *format, OSTRM *stream, double value)
{
    char digits[FLOAT_TEXT_SIZE];
    char signText[16];
    char padText[16];
    int zeroPadding = 0;
    int rightPadding;
    int leftPadding;
    int repeat;
    int digitCount;
    int signLength;
    int length;
    int negative;
    if (format->cchPrec == 0 && format->fPrec == 0) {
        format->cchPrec = DEFAULT_PRECISION;
    } else if (format->fPrec != 0 && format->chType == 'g') {
        format->cchPrec = 1;
    }
    negative = value < 0.0;
    if (negative)
        value = 0.0 - value;
    signText[0] = 0;
    if (negative)
        *(unsigned short *)signText = RO_002A9460;
    else if (format->fPlus)
        *(unsigned short *)signText = RO_002A9468;
    else if (format->fSpace)
        *(unsigned short *)signText = RO_002A9470;
    signLength = strlen(signText);
    digitCount = CchAchFromDouble__FPciP3TFTd(digits, FLOAT_DIGITS_SIZE, format, value);
    digits[digitCount] = 0;
    if (format->fUpper)
        UpperizePchz__FPc(digits);
    length = signLength + digitCount;
    leftPadding = 0;
    rightPadding = 0;
    if (length < format->cchWidth) {
        int padding = format->cchWidth - length;
        if (format->fLeft)
            rightPadding = padding;
        else if (format->fZero && digitCount != 0)
            zeroPadding = padding;
        else
            leftPadding = padding;
    }
    padText[0] = ' ';
    repeat = leftPadding;
    while (repeat-- > 0) {
        if (stream->CbWrite(padText, 1) != 1)
            break;
    }
    repeat = zeroPadding;
    stream->CbWrite(signText, signLength);
    padText[0] = '0';
    while (repeat-- > 0) {
        if (stream->CbWrite(padText, 1) != 1)
            break;
    }
    stream->CbWrite(digits, digitCount);
    repeat = rightPadding;
    padText[0] = ' ';
    while (repeat-- > 0) {
        if (stream->CbWrite(padText, 1) != 1)
            break;
    }
}
