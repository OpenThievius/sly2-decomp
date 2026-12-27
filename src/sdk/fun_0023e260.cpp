// SPDX-License-Identifier: GPL-3.0-or-later
#include "softfloat.h"
#include "sdk_api.h"
extern "C" {
extern void func_0023D468(u64* in, UNPACKEDDOUBLE* out);
extern UNPACKEDDOUBLE* func_0023D508(UNPACKEDDOUBLE*, UNPACKEDDOUBLE*, UNPACKEDDOUBLE*);
extern u64 func_0023D338(UNPACKEDDOUBLE* p);

float func_0023E260(int cls, u32 sign, int exp, u32 frac) { UNPACKEDFLOAT in; in.kind = cls; in.sign = sign; in.exponent = exp; in.fraction = frac; return func_0023DFF8(&in); }
}
