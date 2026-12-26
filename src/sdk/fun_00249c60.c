// SPDX-License-Identifier: GPL-3.0-or-later
#include "mathbits.h"
int func_00249C60(double x) {
    int hx;
    GET_HIGH_WORD(hx, x);
    return (int)(((unsigned)((hx & 0x7fffffff) - 0x7ff00000)) >> 31);
}
