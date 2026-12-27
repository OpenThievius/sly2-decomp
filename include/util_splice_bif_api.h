/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_UTIL_SPLICE_BIF_API_H
#define SLY2_UTIL_SPLICE_BIF_API_H
#include "types.h"

extern "C" {
QW ClampVectorLength(QW vector, float limit);
float ComputeAngleBetweenVectors(QW a, QW b, QW *normal);
QW GetPerpendicularVector(QW vec);
void GetVectorAngles(QW vec, float *pan, float *tilt);
}

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void ConvertOffsetToCylindrical(QW vec, float *panOut, float *radiusOut, float *heightOut);
void ConvertOffsetToSpherical(QW vec, float *panOut, float *tiltOut, float *lengthOut);
}
#endif

#endif
