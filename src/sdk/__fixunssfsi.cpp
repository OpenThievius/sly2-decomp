// SPDX-License-Identifier: GPL-3.0-or-later
#include "softfloat.h"
#include "sdk_api.h"
extern "C" {
extern void __unpack_d(u64* in, UNPACKEDDOUBLE* out);
extern UNPACKEDDOUBLE* _fpadd_parts(UNPACKEDDOUBLE*, UNPACKEDDOUBLE*, UNPACKEDDOUBLE*);
extern u64 __pack_d(UNPACKEDDOUBLE* p);

static inline int iszero(UNPACKEDFLOAT* p) { return p->kind == 2; }
static inline int isnan(UNPACKEDFLOAT* p) { return p->kind < 2; }
static inline int isinf(UNPACKEDFLOAT* p) { return p->kind == 4; }
u32 __fixunssfsi(float a) { UNPACKEDFLOAT in; __unpack_f(&a, &in); if (iszero(&in)) return 0; if (isnan(&in)) return 0; if (in.sign) return 0; if (isinf(&in)) return 0xFFFFFFFF; if (in.exponent < 0) return 0; if (in.exponent >= 32) return 0xFFFFFFFF; if (in.exponent >= 31) return in.fraction << (in.exponent - 30); return in.fraction >> (30 - in.exponent); }
}
