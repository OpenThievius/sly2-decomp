// SPDX-License-Identifier: GPL-3.0-or-later
#include "mathexception.h"
extern "C" {
double __ieee754_pow(double, double);
int dpcmp(double, double);
int *func_002401C8(void);
int func_00249C60(double);
int func_00249C80(double);
int matherr(MATHEXCEPTION *);
double rint(double);
extern const char RO_002AB8D0[];
extern const double RO_002AB8D8;
extern const double RO_002AC130;
extern const int RO_002AC138;

double pow(double x, double y)
{
    MATHEXCEPTION exc;
    double z = __ieee754_pow(x, y);
    if (RO_002AC138 == -1 || func_00249C80(y) != 0) {
        return z;
    }
    if (func_00249C80(x) != 0) {
        if (dpcmp(y, 0.0) == 0) {
            exc.type = 1;
            exc.name = RO_002AB8D0;
            exc.errorNumber = 0;
            exc.firstArgument = x;
            exc.secondArgument = y;
            exc.returnValue = x;
            if (RO_002AC138 == 2) {
                exc.returnValue = 1.0;
            } else if (matherr(&exc) == 0) {
                *func_002401C8() = 0x21;
            }
            if (exc.errorNumber != 0) {
                *func_002401C8() = exc.errorNumber;
            }
            return exc.returnValue;
        }
        return z;
    }
    if (dpcmp(x, 0.0) == 0) {
        if (dpcmp(y, 0.0) == 0) {
            exc.type = 1;
            exc.name = RO_002AB8D0;
            exc.errorNumber = 0;
            exc.firstArgument = x;
            exc.secondArgument = y;
            exc.returnValue = 0.0;
            if (RO_002AC138 != 0) {
                exc.returnValue = 1.0;
            } else if (matherr(&exc) == 0) {
                *func_002401C8() = 0x21;
            }
            if (exc.errorNumber != 0) {
                *func_002401C8() = exc.errorNumber;
            }
            return exc.returnValue;
        }
        if (func_00249C60(y) != 0 && dpcmp(y, 0.0) < 0) {
            exc.type = 1;
            exc.name = RO_002AB8D0;
            exc.errorNumber = 0;
            exc.firstArgument = x;
            exc.secondArgument = y;
            if (RO_002AC138 == 0) {
                exc.returnValue = 0.0;
            } else {
                exc.returnValue = 0.0 - RO_002AC130;
            }
            if (RO_002AC138 == 2) {
                *func_002401C8() = 0x21;
            } else if (matherr(&exc) == 0) {
                *func_002401C8() = 0x21;
            }
            if (exc.errorNumber != 0) {
                *func_002401C8() = exc.errorNumber;
            }
            return exc.returnValue;
        }
        return z;
    }
    if (func_00249C60(z) == 0 && func_00249C60(x) != 0 && func_00249C60(y) != 0) {
        if (func_00249C80(z) != 0) {
            exc.type = 1;
            exc.name = RO_002AB8D0;
            exc.errorNumber = 0;
            exc.firstArgument = x;
            exc.secondArgument = y;
            if (RO_002AC138 == 0) {
                exc.returnValue = 0.0;
            } else {
                exc.returnValue = RO_002AB8D8;
            }
            if (RO_002AC138 == 2 || matherr(&exc) == 0) {
                *func_002401C8() = 0x21;
            }
        } else {
            exc.type = 3;
            exc.name = RO_002AB8D0;
            exc.errorNumber = 0;
            exc.firstArgument = x;
            exc.secondArgument = y;
            if (RO_002AC138 == 0) {
                exc.returnValue = 3.40282346638528859812e+38;
                y *= 0.5;
                if (dpcmp(x, 0.0) < 0 && dpcmp(rint(y), y) != 0) {
                    exc.returnValue = -3.40282346638528859812e+38;
                }
            } else {
                exc.returnValue = RO_002AC130;
                y *= 0.5;
                if (dpcmp(x, 0.0) < 0 && dpcmp(rint(y), y) != 0) {
                    exc.returnValue = 0.0 - RO_002AC130;
                }
            }
            if (RO_002AC138 == 2) {
                *func_002401C8() = 0x22;
            } else if (matherr(&exc) == 0) {
                *func_002401C8() = 0x22;
            }
        }
        if (exc.errorNumber != 0) {
            *func_002401C8() = exc.errorNumber;
        }
        return exc.returnValue;
    }
    if (dpcmp(z, 0.0) == 0 && func_00249C60(x) != 0 && func_00249C60(y) != 0) {
        exc.type = 4;
        exc.name = RO_002AB8D0;
        exc.errorNumber = 0;
        exc.firstArgument = x;
        exc.secondArgument = y;
        exc.returnValue = 0.0;
        if (RO_002AC138 == 2) {
            *func_002401C8() = 0x22;
        } else if (matherr(&exc) == 0) {
            *func_002401C8() = 0x22;
        }
        if (exc.errorNumber != 0) {
            *func_002401C8() = exc.errorNumber;
        }
        return exc.returnValue;
    }
    return z;
}
}
