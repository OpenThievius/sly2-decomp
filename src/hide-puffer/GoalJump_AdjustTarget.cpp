// SPDX-License-Identifier: GPL-3.0-or-later
#include "goals.h"
#include "stepguard.h"
#include "xf.h"
#include "xfm.h"
#include "vu0inline.h"

static inline QW RotateByMatrix(const MATRIX3Q *pmat, QW vector)
{
    return TransformVector(vector, pmat->row[0], pmat->row[1], pmat->row[2]);
}

/* Moves the jump's target from the reference point to the guard's root: the root's own offset, then the path reference's local
   position turned by the landing matrix, are taken off. */
extern "C" void GoalJump_AdjustTarget(GOALJUMP *self)
{
    STEPGUARD *pguard = GOAL_GUARD(self);
    self->posTarget = VectorSub(VectorSub(self->posTarget, pguard->pxfRoot->mat.row[3]),
                                RotateByMatrix(&self->mat, ((XFM *)pguard->prefPath)->matLocal.row[3]));
}
