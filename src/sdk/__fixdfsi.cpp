// SPDX-License-Identifier: GPL-3.0-or-later
#include "softfloat.h"
#include "sdk_api.h"
extern "C" {
extern void __unpack_d(double*, UNPACKEDDOUBLE*);
extern UNPACKEDDOUBLE* _fpadd_parts(UNPACKEDDOUBLE*, UNPACKEDDOUBLE*, UNPACKEDDOUBLE*);
extern u64 __pack_d(UNPACKEDDOUBLE* p);

static inline int iszero(UNPACKEDDOUBLE* p) { return p->kind == 2; }
static inline int isnan(UNPACKEDDOUBLE* p) { return p->kind < 2; }
static inline int isinf(UNPACKEDDOUBLE* p) { return p->kind == 4; }
int __fixdfsi(double a) { UNPACKEDDOUBLE in; u64 t; __unpack_d(&a, &in); if (iszero(&in)) return 0; if (isnan(&in)) return 0; if (isinf(&in)) return in.sign ? -2147483647 - 1 : 2147483647; if (in.exponent < 0) return 0; if (in.exponent >= 31) return in.sign ? -2147483647 - 1 : 2147483647; t = in.fraction.ll >> (60 - in.exponent); return in.sign ? -(int) t : (int) t; }
}
