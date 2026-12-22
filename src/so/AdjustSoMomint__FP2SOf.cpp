// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "matrix3q.h"
#include "so.h"
#include "phys.h"

int FInvertMatrix3(MATRIX3 *, MATRIX3 *);

union VU_SCALE { QW q; VECTOR v; };

/* every lane of the matrix times scale */
static inline MATRIX3Q ScaleMatrix(const MATRIX3Q &matrix, float scale) return matResult;
{
    VU_SCALE factor;
    factor.q = VectorFromFloat(scale);
    MATRIX3Q scaled;
    scaled.row[0] = VectorScaleX(matrix.row[0], factor.q);
    scaled.row[1] = VectorScaleX(matrix.row[1], factor.q);
    scaled.row[2] = VectorScaleX(matrix.row[2], factor.q);
    matResult = scaled;
}

/* scales the moment of inertia and refreshes its inverse (zero when it has none) */
void AdjustSoMomint(SO *so, float scale)
{
    so->pphys->momint = ScaleMatrix(so->pphys->momint, scale);
    if (!FInvertMatrix3((MATRIX3 *)&so->pphys->momint, (MATRIX3 *)&so->pphys->matTorqueScale))
        memset((MATRIX3 *)&so->pphys->matTorqueScale, 0, sizeof(MATRIX3));
}
