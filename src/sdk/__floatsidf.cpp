// SPDX-License-Identifier: GPL-3.0-or-later
#include "softfloat.h"
extern "C" {
extern void func_0023D468(double*, UNPACKEDDOUBLE*);
extern UNPACKEDDOUBLE* func_0023D508(UNPACKEDDOUBLE*, UNPACKEDDOUBLE*, UNPACKEDDOUBLE*);
extern double func_0023D338(UNPACKEDDOUBLE*);
extern int func_0023DC18(UNPACKEDDOUBLE*, UNPACKEDDOUBLE*);
extern double func_0023DF70(int, u32, int, u64);
extern float func_0023DFF8(UNPACKEDFLOAT*);
extern void func_0023E108(float*, UNPACKEDFLOAT*);
extern float func_0023E260(int, u32, int, u32);

double __floatsidf(int a) { UNPACKEDDOUBLE in; in.kind = 3; in.sign = ((u32) a) >> 31; if (!a) { in.kind = 2; } else { in.exponent = 60; if (in.sign) { if (a == -2147483647 - 1) return -2147483648.0; in.fraction.ll = -a; } else in.fraction.ll = a; while (in.fraction.ll < 0x1000000000000000ULL) { in.fraction.ll <<= 1; in.exponent -= 1; } } return func_0023D338(&in); }
}
