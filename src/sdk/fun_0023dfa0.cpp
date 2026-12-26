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

float func_0023DFA0(double a) { UNPACKEDDOUBLE in; u32 f; func_0023D468(&a, &in); f = (u32) (in.fraction.ll >> 30); if (in.fraction.ll & 0x3FFFFFFF) f |= 1; return func_0023E260(in.kind, in.sign, in.exponent, f); }
}
