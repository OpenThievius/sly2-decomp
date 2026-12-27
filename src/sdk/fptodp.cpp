// SPDX-License-Identifier: GPL-3.0-or-later
#include "softfloat.h"
#include "sdk_api.h"
extern "C" {
extern void func_0023D468(u64* in, UNPACKEDDOUBLE* out);
extern UNPACKEDDOUBLE* func_0023D508(UNPACKEDDOUBLE*, UNPACKEDDOUBLE*, UNPACKEDDOUBLE*);
extern u64 func_0023D338(UNPACKEDDOUBLE* p);

double fptodp(float a) { UNPACKEDFLOAT in; func_0023E108(&a, &in); return func_0023DF70(in.kind, in.sign, in.exponent, ((u64) in.fraction) << 30); }
}
