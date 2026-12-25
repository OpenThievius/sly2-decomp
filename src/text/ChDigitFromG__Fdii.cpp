#include "sly2.h"
extern const unsigned char D_002C40C8[]; // the digits 0 to 9, then a to f
double GTrunc(double);
extern "C" double pow(double, double);
extern "C" double __floatsidf(int);
extern "C" double __muldf3(double, double);
extern "C" double mul_dl(double, s64) __asm__("__muldf3");
extern "C" double __subdf3(double, double);
extern "C" int __fixdfsi(double);

#define SIGNIFICANT_DIGITS 15
#define ONE_TENTH_BITS 0x3FB999999999999AL // 0.1 as the bits of a double

// The digit of value at 10^exponent, 0 outside the significant digits from the first one on.
unsigned char ChDigitFromG(double value, int firstExponent, int exponent)
{
    int digit;
    if (firstExponent < exponent || exponent <= firstExponent - SIGNIFICANT_DIGITS) {
        digit = 0;
    } else {
        double scaled = GTrunc(__muldf3(value, pow(10.0, __floatsidf(-exponent))));
        double tenths = GTrunc(mul_dl(scaled, ONE_TENTH_BITS));
        digit = __fixdfsi(__subdf3(scaled, __muldf3(tenths, 10.0)));
    }
    return D_002C40C8[digit];
}
