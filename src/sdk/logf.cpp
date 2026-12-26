// SPDX-License-Identifier: GPL-3.0-or-later
#include "mathexception.h"
extern "C" {
double __ieee754_log10(double);
int dpcmp(double, double);
int *func_002401C8(void);
int func_00249C80(double);
int matherr(struct MATHEXCEPTION *);
extern const double RO_002AC130;
extern const int RO_002AC138;

double logf(double x)
{
    struct MATHEXCEPTION exc;
    double z = __ieee754_log10(x);
    int version = RO_002AC138;
    if (version == -1 || func_00249C80(x) != 0) {
        return z;
    }
    if (dpcmp(x, 0.0) <= 0) {
        exc.errorNumber = 0;
        exc.name = "log10";
        exc.firstArgument = x;
        exc.secondArgument = x;
        if (version == 0) {
            exc.returnValue = -3.4028234663852886e+38;
        } else {
            exc.returnValue = 0.0 - RO_002AC130;
        }
        if (dpcmp(x, 0.0) == 0) {
            exc.type = 2;
            if (RO_002AC138 == 2) {
                *func_002401C8() = 0x22;
            } else if (matherr(&exc) == 0) {
                *func_002401C8() = 0x21;
            }
        } else {
            exc.type = 1;
            if (RO_002AC138 == 2) {
                *func_002401C8() = 0x21;
            } else if (matherr(&exc) == 0) {
                *func_002401C8() = 0x21;
            }
        }
        if (exc.errorNumber != 0) {
            *func_002401C8() = exc.errorNumber;
        }
        return exc.returnValue;
    }
    return z;
}
}
