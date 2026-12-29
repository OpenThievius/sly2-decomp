/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The smaller and the larger of two floats, and a float held within bounds. C and C++. */
#ifndef SLY2_GMATH_H
#define SLY2_GMATH_H

/* g held within gMin and gMax */
static inline float GLimit(float g, float gMin, float gMax)
{
    if (g < gMin)
        return gMin;
    if (gMax < g)
        return gMax;
    return g;
}

#ifdef __cplusplus
#ifdef __mips__
static inline float GMin(float a, float b) { return a <? b; }
static inline float GMax(float a, float b) { return a >? b; }
#else
static inline float GMin(float a, float b) { return a < b ? a : b; } /* host: clang has no <? and >? */
static inline float GMax(float a, float b) { return a > b ? a : b; }
#endif
#endif

#endif
