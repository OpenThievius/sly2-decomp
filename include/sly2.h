/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Shared basics for the sources (gcc 2.95, SN ProDG ee-gcc 2.95.3 build 1.36). */
#ifndef SLY2_H
#define SLY2_H
#include "types.h"
/* C++ linkage on purpose: an extern "C" memcpy is a gcc builtin and gets inlined; the game calls it */
void *memcpy(void *, const void *, unsigned int);
/* memset is called by its C name: retail's calls link to `memset`, not the C++ `memset__FPviUi` */
#ifdef __cplusplus
extern "C" void *memset(void *, int, unsigned int);
#else
void *memset(void *, int, unsigned int);
#endif
/* four floats by name or by index, as MATRIX4 has its rows (ruled 2026-12-23): used by ProjectBlipgTransform. Sony's gcc 2.9, which builds the SDK range, rejects the unnamed struct, so its sources see the plain one: same layout */
#if defined(__GNUC__) && __GNUC__ == 2 && __GNUC_MINOR__ < 95
struct VECTOR { float x, y, z, w; } __attribute__((aligned(16)));
#else
struct VECTOR { union { struct { float x, y, z, w; }; float f[4]; }; } __attribute__((aligned(16)));
#endif
struct MATRIX3 { float mat[3][4]; };                            /* 4-byte aligned: copies call memcpy */
/* copies are lq/sq; row n read or written as one quadword (row 3 is the position in an XF's matrices) */
struct MATRIX4 { union { float mat[4][4]; QW row[4]; }; } __attribute__((aligned(16)));

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void GreyColor_1ed2d8(VECTOR *prgb);
}
#endif

#endif
