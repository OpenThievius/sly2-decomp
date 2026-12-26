// SPDX-License-Identifier: GPL-3.0-or-later
#include "mathbits.h"
int func_0024A098(float x) {
    int ix;
    GET_FLOAT_WORD(ix, x);
    return (int)(((unsigned)((ix & 0x7fffffff) - 0x7f800000)) >> 31);
}
