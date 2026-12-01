// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "matrix3q.h"
struct PHYS { MATRIX3Q momint; MATRIX3 inverse; };
struct SO { char pad[0xE8]; PHYS *phys; };
int FInvertMatrix3__FP7MATRIX3T0(MATRIX3 *, MATRIX3 *);
void AdjustSoMomint__FP2SOf(SO *so, float r)
{
    MATRIX3Q copy;
    PHYS *phys = so->phys;
    VectorHolder scale = VectorHolderFromFloat(r);
    MATRIX3Q scaled;
    const MATRIX3Q *source = &phys->momint;
    scaled.row[0] = VectorScaleX(source->row[0], scale.m_q);
    scaled.row[1] = VectorScaleX(source->row[1], scale.m_q);
    scaled.row[2] = VectorScaleX(source->row[2], scale.m_q);
    memcpy(&copy, &scaled, 0x30);
    phys->momint = copy;
    if (!FInvertMatrix3__FP7MATRIX3T0((MATRIX3 *)&so->phys->momint, &so->phys->inverse))
        memset(&so->phys->inverse, 0, 0x30);
}
