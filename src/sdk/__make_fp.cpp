// SPDX-License-Identifier: GPL-3.0-or-later
#include "softfloat.h"
#include "sdk_api.h"
extern "C" {
extern void __unpack_d(u64* in, UNPACKEDDOUBLE* out);
extern UNPACKEDDOUBLE* _fpadd_parts(UNPACKEDDOUBLE*, UNPACKEDDOUBLE*, UNPACKEDDOUBLE*);
extern u64 __pack_d(UNPACKEDDOUBLE* p);

float __make_fp(int cls, u32 sign, int exp, u32 frac) { UNPACKEDFLOAT in; in.kind = cls; in.sign = sign; in.exponent = exp; in.fraction = frac; return __pack_f(&in); }
}
