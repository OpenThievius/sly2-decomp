// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "matrix3q.h"
#include "vu0inline.h"

extern "C" {
extern const QW g_2a2dc0;
void BuildRotateVectorsMatrix(MATRIX3Q *, QW, QW);
}

/* Builds the rotation that keeps the forward axis (row 2 of mat) and puts the world up (g_2a2dc0) on it; writes it to out (a scratch
   copy when out is null). With outRelative, also writes the rows of mat carried through that rotation. */
void TiltMatUpright(MATRIX3 *mat, MATRIX3 *out, MATRIX3 *outRelative)
{
    MATRIX3Q discarded;
    MATRIX3Q upright;
    MATRIX3Q *destination = out ? (MATRIX3Q *)out : &discarded;
    MATRIX3Q *source = (MATRIX3Q *)mat;
    BuildRotateVectorsMatrix(&upright, source->row[2], g_2a2dc0);
    QW rightAxis = upright.row[0];
    QW upAxis = upright.row[1];
    QW forwardAxis = upright.row[2];
    destination->row[0] = rightAxis;
    destination->row[1] = upAxis;
    destination->row[2] = forwardAxis;
    if (outRelative != 0) {
        MATRIX3Q *relative = (MATRIX3Q *)outRelative;
        MATRIX3Q carried;
        carried.row[2] = TransformVector(source->row[2], rightAxis, upAxis, forwardAxis);
        carried.row[0] = TransformVector(source->row[0], rightAxis, upAxis, forwardAxis);
        carried.row[1] = TransformVector(source->row[1], rightAxis, upAxis, forwardAxis);
        relative->row[2] = carried.row[2];
        relative->row[0] = carried.row[0];
        relative->row[1] = carried.row[1];
        upright = carried;
    }
}
