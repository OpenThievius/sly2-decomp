// SPDX-License-Identifier: GPL-3.0-or-later
#include "softfloat.h"
#include "sdk_api.h"
extern "C" {
extern void __unpack_d(u64* in, UNPACKEDDOUBLE* out);
extern UNPACKEDDOUBLE* _fpadd_parts(UNPACKEDDOUBLE*, UNPACKEDDOUBLE*, UNPACKEDDOUBLE*);
extern u64 __pack_d(UNPACKEDDOUBLE* p);

double fptodp(float a) { UNPACKEDFLOAT in; __unpack_f(&a, &in); return __make_dp(in.kind, in.sign, in.exponent, ((u64) in.fraction) << 30); }
}
