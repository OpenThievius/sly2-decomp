// SPDX-License-Identifier: GPL-3.0-or-later
#include "tft.h"
#define INTEGER_TEXT_SIZE 0x50
#define INTEGER_DIGITS_SIZE 0x40

struct OSTRM {
    int CbWrite(void *bytes, int byteCount);
};
struct UL {
    u64 ul;
};
extern "C" {
int FNegTftUl__FP3TFTP2UL(TFT *format, UL *argument);
int UnRadixFromChConversion__Fc(unsigned char conversion);
int CchAchFromUl__FPciUlUi(char *buffer, int size, u64 value, unsigned radix);
void UpperizePchz__FPc(char *text);
int strlen(const char *);
extern unsigned short RO_002A9460; // "-"
extern unsigned short RO_002A9468; // "+"
extern unsigned short RO_002A9470; // " "
extern unsigned short RO_002A9480; // "0"
extern char RO_002A9478[]; // "0b"
extern char RO_002A9488[]; // "0x"
}

// Writes an integer conversion: the padding, the sign or radix prefix, the zero padding and the digits.
void WriteTftUl__FP3TFTP5OSTRMUl(TFT *format, OSTRM *stream, u64 value)
{
    char digits[INTEGER_TEXT_SIZE];
    char prefix[0x10];
    char padText[0x10];
    UL argument;
    int length;
    int leftPadding;
    int rightPadding;
    int zeroPadding;
    int prefixLength;
    int digitCount;
    int repeat;

    argument.ul = value;
    if (format->fPrec != 0 || format->cchPrec != 0)
        format->fZero = 0;
    if (format->fPrec != 0 && argument.ul == 0) {
        prefixLength = 0;
        zeroPadding = 0;
        digitCount = 0;
    } else {
        int negative = FNegTftUl__FP3TFTP2UL(format, &argument);
        zeroPadding = format->cchPrec;
        prefix[0] = 0;
        switch (format->chType) {
        case 'd':
        case 'i':
            if (negative)
                *(unsigned short *)prefix = RO_002A9460;
            else if (format->fPlus)
                *(unsigned short *)prefix = RO_002A9468;
            else if (format->fSpace)
                *(unsigned short *)prefix = RO_002A9470;
            zeroPadding -= strlen(prefix);
            break;
        case 'b':
            if (format->fAlt) {
                *(unsigned short *)prefix = *(unsigned short *)RO_002A9478;
                prefix[2] = RO_002A9478[2];
            }
            break;
        case 'o':
            if (format->fAlt)
                *(unsigned short *)prefix = RO_002A9480;
            break;
        case 'x':
            if (format->fAlt) {
                *(unsigned short *)prefix = *(unsigned short *)RO_002A9488;
                prefix[2] = RO_002A9488[2];
            }
            break;
        }
        prefixLength = strlen(prefix);
        digitCount = CchAchFromUl__FPciUlUi(digits, INTEGER_DIGITS_SIZE, argument.ul, UnRadixFromChConversion__Fc(format->chType));
        zeroPadding -= digitCount;
        zeroPadding = zeroPadding >= 0 ? zeroPadding : 0;
    }
    digits[digitCount] = 0;
    if (format->fUpper) {
        UpperizePchz__FPc(prefix);
        UpperizePchz__FPc(digits);
    }
    length = prefixLength + zeroPadding + digitCount;
    leftPadding = 0;
    rightPadding = 0;
    if (length < format->cchWidth) {
        int padding = format->cchWidth - length;
        if (format->fLeft)
            rightPadding = padding;
        else if (format->fZero == 0)
            leftPadding = padding;
        else if (digitCount != 0)
            zeroPadding += padding;
        else
            leftPadding = padding;
    }
    padText[0] = ' ';
    repeat = leftPadding;
    while (repeat-- > 0) {
        if (stream->CbWrite(padText, 1) != 1)
            break;
    }
    stream->CbWrite(prefix, prefixLength);
    padText[0] = '0';
    repeat = zeroPadding;
    while (repeat-- > 0) {
        if (stream->CbWrite(padText, 1) != 1)
            break;
    }
    stream->CbWrite(digits, digitCount);
    padText[0] = ' ';
    repeat = rightPadding;
    while (repeat-- > 0) {
        if (stream->CbWrite(padText, 1) != 1)
            break;
    }
}
