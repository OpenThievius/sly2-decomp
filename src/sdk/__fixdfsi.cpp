// SPDX-License-Identifier: GPL-3.0-or-later
#include "softfloat.h"
#include "sdk_api.h"
extern "C" {
extern void func_0023D468(double*, UNPACKEDDOUBLE*);
extern UNPACKEDDOUBLE* func_0023D508(UNPACKEDDOUBLE*, UNPACKEDDOUBLE*, UNPACKEDDOUBLE*);
extern double func_0023D338(UNPACKEDDOUBLE*);

static inline int iszero(UNPACKEDDOUBLE* p) { return p->kind == 2; }
static inline int isnan(UNPACKEDDOUBLE* p) { return p->kind < 2; }
static inline int isinf(UNPACKEDDOUBLE* p) { return p->kind == 4; }
int __fixdfsi(double a) { UNPACKEDDOUBLE in; u64 t; func_0023D468(&a, &in); if (iszero(&in)) return 0; if (isnan(&in)) return 0; if (isinf(&in)) return in.sign ? -2147483647 - 1 : 2147483647; if (in.exponent < 0) return 0; if (in.exponent >= 31) return in.sign ? -2147483647 - 1 : 2147483647; t = in.fraction.ll >> (60 - in.exponent); return in.sign ? -(int) t : (int) t; }
}
