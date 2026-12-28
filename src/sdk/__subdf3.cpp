// SPDX-License-Identifier: GPL-3.0-or-later
#include "softfloat.h"
#include "sdk_api.h"
extern "C" {
extern void __unpack_d(double*, UNPACKEDDOUBLE*);
extern UNPACKEDDOUBLE* _fpadd_parts(UNPACKEDDOUBLE*, UNPACKEDDOUBLE*, UNPACKEDDOUBLE*);
extern double __pack_d(UNPACKEDDOUBLE*);

double __subdf3(double a, double b) { UNPACKEDDOUBLE x, y, t; __unpack_d(&a, &x); __unpack_d(&b, &y); y.sign ^= 1; return __pack_d(_fpadd_parts(&x, &y, &t)); }
}
