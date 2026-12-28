// SPDX-License-Identifier: GPL-3.0-or-later
#include "softfloat.h"
#include "sdk_api.h"
extern "C" {
extern void __unpack_d(u64* in, UNPACKEDDOUBLE* out);
extern UNPACKEDDOUBLE* _fpadd_parts(UNPACKEDDOUBLE*, UNPACKEDDOUBLE*, UNPACKEDDOUBLE*);
extern u64 __pack_d(UNPACKEDDOUBLE* p);
typedef struct { u32 fraction : 23; u32 exp : 8; u32 sign : 1; } fbits;
void __unpack_f(float* arg, UNPACKEDFLOAT* dst) { fbits* s = (fbits*) arg; u32 frac = s->fraction; int e = s->exp; u32 sign = s->sign; dst->sign = sign; if (e == 0) { dst->kind = 2; } else if (e == 0xFF) { if (frac == 0) { dst->kind = 4; } else { if (frac & 0x100000) dst->kind = 1; else dst->kind = 0; dst->fraction = frac; } } else { dst->exponent = e - 127; dst->kind = 3; dst->fraction = (frac << 7) | 0x40000000; } }
}
