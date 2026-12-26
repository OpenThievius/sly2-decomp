/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The bits of a float or a double, read and written through a union by the maths library of the SDK range (fabsf, __kernel_sinf,
   __ieee754_pow and the others). C and C++. */
#ifndef SLY2_MATHBITS_H
#define SLY2_MATHBITS_H
#include "types.h"

typedef union {
    f32 value;
    u32 word;
} ieee_float_shape_type;

typedef union {
    double value;
    struct {
        u32 lsw;
        u32 msw;
    } parts;
    u64 l;
} ieee_double_shape_type;

#define GET_FLOAT_WORD(i, d) do { ieee_float_shape_type gf_u; gf_u.value = (d); (i) = gf_u.word; } while (0)
#define SET_FLOAT_WORD(d, i) do { ieee_float_shape_type sf_u; sf_u.word = (i); (d) = sf_u.value; } while (0)
#define EXTRACT_WORDS(ix0, ix1, d) do { ieee_double_shape_type ew_u; ew_u.value = (d); (ix0) = ew_u.parts.msw; (ix1) = ew_u.parts.lsw; } while (0)
#define GET_HIGH_WORD(i, d) do { ieee_double_shape_type gh_u; gh_u.value = (d); (i) = gh_u.parts.msw; } while (0)
#define GET_LOW_WORD(i, d) do { ieee_double_shape_type gl_u; gl_u.value = (d); (i) = gl_u.parts.lsw; } while (0)
#define SET_HIGH_WORD(d, v) do { ieee_double_shape_type sh_u; sh_u.value = (d); sh_u.parts.msw = (v); (d) = sh_u.value; } while (0)
#define SET_LOW_WORD(d, v) do { ieee_double_shape_type sl_u; sl_u.value = (d); sl_u.parts.lsw = (v); (d) = sl_u.value; } while (0)
#endif
