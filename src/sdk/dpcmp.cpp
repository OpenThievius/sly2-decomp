// SPDX-License-Identifier: GPL-3.0-or-later
#include "softfloat.h"
#include "sdk_api.h"
extern "C" {
extern void __unpack_d(double*, UNPACKEDDOUBLE*);
extern UNPACKEDDOUBLE* _fpadd_parts(UNPACKEDDOUBLE*, UNPACKEDDOUBLE*, UNPACKEDDOUBLE*);
extern u64 __pack_d(UNPACKEDDOUBLE* p);

int dpcmp(double a, double b) { UNPACKEDDOUBLE x, y; __unpack_d(&a, &x); __unpack_d(&b, &y); return __fpcmp_parts_d(&x, &y); }
}
