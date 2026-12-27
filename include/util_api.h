/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_UTIL_API_H
#define SLY2_UTIL_API_H
#include "types.h"

struct SMP;

extern "C" {
int CSolveQuadratic(float a, float b, float c, float *roots);
s32 NRandInRange(s32 low, s32 high);
float RadSmooth__FfffP3SMPPf(float current, float target, float dt, SMP *smooth, float *speedOut);
}

#endif
