// SPDX-License-Identifier: GPL-3.0-or-later
#include "softfloat.h"
#include "sdk_api.h"
extern "C" {
extern void func_0023D468(double*, UNPACKEDDOUBLE*);
extern UNPACKEDDOUBLE* func_0023D508(UNPACKEDDOUBLE*, UNPACKEDDOUBLE*, UNPACKEDDOUBLE*);
extern double func_0023D338(UNPACKEDDOUBLE*);

double __subdf3(double a, double b) { UNPACKEDDOUBLE x, y, t; func_0023D468(&a, &x); func_0023D468(&b, &y); y.sign ^= 1; return func_0023D338(func_0023D508(&x, &y, &t)); }
}
