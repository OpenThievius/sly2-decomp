// SPDX-License-Identifier: GPL-3.0-or-later
#include "mathbits.h"
int func_0024A0C0(float x){ int ix; GET_FLOAT_WORD(ix,x); ix &= 0x7fffffff; ix = 0x7f800000 - ix; return (unsigned)ix >> 31;}
