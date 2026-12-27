/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "mathbits.h"
/* Clears the sign bit of the argument's word, read and written through the same union macros as fabs and __kernel_sinf. */
float fabsf(float x) {
    unsigned int word;
    GET_FLOAT_WORD(word, x);
    SET_FLOAT_WORD(x, word & 0x7fffffff);
    return x;
}
