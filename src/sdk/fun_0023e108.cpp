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
typedef struct { u32 fraction : 23; u32 exp : 8; u32 sign : 1; } fbits;
void func_0023E108(float* arg, UNPACKEDFLOAT* dst) { fbits* s = (fbits*) arg; u32 frac = s->fraction; int e = s->exp; u32 sign = s->sign; dst->sign = sign; if (e == 0) { dst->kind = 2; } else if (e == 0xFF) { if (frac == 0) { dst->kind = 4; } else { if (frac & 0x100000) dst->kind = 1; else dst->kind = 0; dst->fraction = frac; } } else { dst->exponent = e - 127; dst->kind = 3; dst->fraction = (frac << 7) | 0x40000000; } }
}
