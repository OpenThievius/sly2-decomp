// SPDX-License-Identifier: GPL-3.0-or-later
#include "softfloat.h"
#include "sdk_api.h"
extern "C" {
extern void __unpack_d(double*, UNPACKEDDOUBLE*);
extern UNPACKEDDOUBLE* _fpadd_parts(UNPACKEDDOUBLE*, UNPACKEDDOUBLE*, UNPACKEDDOUBLE*);
extern u64 __pack_d(UNPACKEDDOUBLE* p);

float func_0023DFA0(double a) { UNPACKEDDOUBLE in; u32 f; __unpack_d(&a, &in); f = (u32) (in.fraction.ll >> 30); if (in.fraction.ll & 0x3FFFFFFF) f |= 1; return __make_fp(in.kind, in.sign, in.exponent, f); }
}
