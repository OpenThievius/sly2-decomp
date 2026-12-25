// SPDX-License-Identifier: GPL-3.0-or-later
#include "tft.h"
extern const unsigned char D_002C40C8[]; // the digits 0 to 9, then a to f
unsigned char ChDigitFromG(double value, int firstExponent, int digitExponent);
extern "C" {
int ExpFirstFromG__Fd(double value);
double pow(double, double);
double __floatsidf(int);
double __muldf3(double, double);
double __adddf3(double, double);
int __fixdfsi(double);
char *strcpy(char *, const char *);
int strlen(const char *);

#define DOUBLE_EXPONENT_MASK 0x7FF0000000000000UL
#define DOUBLE_MANTISSA_MASK 0xFFFFFFFFFFFFFUL
#define EXPONENT_LEADING_POWER 2 // an exponent is written as three digits, hundreds first

// Writes the digits of an e, f or g conversion (rounded to the precision, trailing zeros dropped for g, e+NNN after an
// exponent form), or "(nan)" or "(inf)", and gives the number of characters.
int CchAchFromDouble__FPciP3TFTd(char *buffer, int size, TFT *format, double value)
{
    union { double number; u64 raw; } bits;
    bits.number = value;
    if ((bits.raw & DOUBLE_EXPONENT_MASK) == DOUBLE_EXPONENT_MASK) {
        strcpy(buffer, (bits.raw & DOUBLE_MANTISSA_MASK) ? "(nan)" : "(inf)");
        return strlen(buffer);
    }
    char *cursor = buffer;
    int firstExponent = ExpFirstFromG__Fd(value);
    int useExponent = format->chType == 'e';
    if (format->chType == 'g') {
        if (firstExponent < -4 || firstExponent >= format->cchPrec) {
            useExponent = 1;
            format->cchPrec = format->cchPrec - 1;
        }
    }
    int roundScale = 0;
    if (useExponent)
        roundScale = firstExponent;
    double rounded = __adddf3(value, __muldf3(pow(10.0, __floatsidf(roundScale - format->cchPrec)), 0.5));
    int roundedExponent = ExpFirstFromG__Fd(rounded);
    if (firstExponent < ExpFirstFromG__Fd(rounded))
        firstExponent = roundedExponent;
    int integerDigits;
    int digitExponent;
    if (useExponent) {
        integerDigits = 1;
        digitExponent = firstExponent;
    } else if (firstExponent >= 0) {
        integerDigits = firstExponent + 1;
        digitExponent = firstExponent;
    } else {
        integerDigits = 1;
        digitExponent = 0;
    }
    while (integerDigits-- > 0)
        *cursor++ = ChDigitFromG(rounded, firstExponent, digitExponent--);
    if (format->fPrec == 0) {
        *cursor++ = '.';
        int fractionDigits = format->cchPrec;
        while (fractionDigits-- > 0)
            *cursor++ = ChDigitFromG(rounded, firstExponent, digitExponent--);
        if (format->chType == 'g') {
            while (buffer < cursor && (unsigned char)cursor[-1] == '0')
                cursor--;
            if (buffer < cursor && (unsigned char)cursor[-1] == '.')
                cursor--;
        }
    }
    if (useExponent) {
        *cursor++ = 'e';
        if (firstExponent < 0) {
            *cursor++ = '-';
            firstExponent = -firstExponent;
        } else {
            *cursor++ = '+';
        }
        int divisor = __fixdfsi(pow(10.0, (double)EXPONENT_LEADING_POWER));
        int power = EXPONENT_LEADING_POWER;
        do {
            power--;
            *cursor++ = D_002C40C8[firstExponent / divisor];
            firstExponent = (firstExponent % divisor) * 10;
        } while (power >= 0);
    }
    return (int)(cursor - buffer);
}
}
