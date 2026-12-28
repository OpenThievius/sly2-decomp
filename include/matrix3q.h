/* SPDX-License-Identifier: GPL-3.0-or-later */
/* MATRIX3Q, a rotation matrix held as three quadword rows (copied with lq/sq): SetGuardHeadingMat copies one into the actor's heading
   (STEP::matHeading, step.h), SetStepRadTarget builds one there, GoalJump_Activate builds one in its goal (guard.h). C and C++. */
#ifndef SLY2_MATRIX3Q_H
#define SLY2_MATRIX3Q_H
#include "types.h"

struct MATRIX3Q {
    QW row[3];
};

#ifdef __cplusplus
/* InvertMatrix3 (0x11B340, C linkage): writes the inverse of the rotation in the second argument into the first; the
   second argument is read, never written. One declaration for every C++ caller. */
extern "C" void InvertMatrix3(MATRIX3Q *, const MATRIX3Q *);
/* LoadRotateMatrixSinCos (0x11B480, C linkage): the rotation about the unit vector `axis` by the angle whose sine and cosine are in
   lane x of the first two arguments, returned by value. */
extern "C" MATRIX3Q LoadRotateMatrixSinCos(QW sine, QW cosine, QW axis);
#endif
#endif
