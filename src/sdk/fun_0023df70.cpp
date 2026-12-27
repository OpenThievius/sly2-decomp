// SPDX-License-Identifier: GPL-3.0-or-later
#include "softfloat.h"
#include "sdk_api.h"
extern "C" {
extern void func_0023D468(u64* in, UNPACKEDDOUBLE* out);
extern UNPACKEDDOUBLE* func_0023D508(UNPACKEDDOUBLE*, UNPACKEDDOUBLE*, UNPACKEDDOUBLE*);
extern double func_0023D338(UNPACKEDDOUBLE*);

double func_0023DF70(int cls, u32 sign, int exp, u64 frac) { UNPACKEDDOUBLE in; in.kind = cls; in.sign = sign; in.exponent = exp; in.fraction.ll = frac; return func_0023D338(&in); }
}
