// SPDX-License-Identifier: GPL-3.0-or-later
extern "C" {
typedef struct { int a, b, c, d, e, f, g, h; } fp;
extern fp* _fpadd_parts(fp*, fp*, fp*);
extern void __unpack_d(double*, fp*);
extern double __pack_d(fp*);
double __adddf3(double a, double b)
{
    fp x, y, z;
    __unpack_d(&a, &x);
    __unpack_d(&b, &y);
    return __pack_d(_fpadd_parts(&x, &y, &z));
}
}
