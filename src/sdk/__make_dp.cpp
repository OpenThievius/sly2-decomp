// SPDX-License-Identifier: GPL-3.0-or-later
#include "softfloat.h"
#include "sdk_api.h"
extern "C" {
extern void __unpack_d(u64* in, UNPACKEDDOUBLE* out);
extern UNPACKEDDOUBLE* _fpadd_parts(UNPACKEDDOUBLE*, UNPACKEDDOUBLE*, UNPACKEDDOUBLE*);
extern double __pack_d(UNPACKEDDOUBLE*);

double __make_dp(int cls, u32 sign, int exp, u64 frac) { UNPACKEDDOUBLE in; in.kind = cls; in.sign = sign; in.exponent = exp; in.fraction.ll = frac; return __pack_d(&in); }
}
