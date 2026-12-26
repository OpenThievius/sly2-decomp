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

static inline int iszero(UNPACKEDFLOAT* p) { return p->kind == 2; }
static inline int isnan(UNPACKEDFLOAT* p) { return p->kind < 2; }
static inline int isinf(UNPACKEDFLOAT* p) { return p->kind == 4; }
u32 func_0023E1C8(float a) { UNPACKEDFLOAT in; func_0023E108(&a, &in); if (iszero(&in)) return 0; if (isnan(&in)) return 0; if (in.sign) return 0; if (isinf(&in)) return 0xFFFFFFFF; if (in.exponent < 0) return 0; if (in.exponent >= 32) return 0xFFFFFFFF; if (in.exponent >= 31) return in.fraction << (in.exponent - 30); return in.fraction >> (30 - in.exponent); }
}
