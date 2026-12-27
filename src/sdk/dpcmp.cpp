// SPDX-License-Identifier: GPL-3.0-or-later
#include "softfloat.h"
#include "sdk_api.h"
extern "C" {
extern void func_0023D468(double*, UNPACKEDDOUBLE*);
extern UNPACKEDDOUBLE* func_0023D508(UNPACKEDDOUBLE*, UNPACKEDDOUBLE*, UNPACKEDDOUBLE*);
extern double func_0023D338(UNPACKEDDOUBLE*);

int dpcmp(double a, double b) { UNPACKEDDOUBLE x, y; func_0023D468(&a, &x); func_0023D468(&b, &y); return func_0023DC18(&x, &y); }
}
