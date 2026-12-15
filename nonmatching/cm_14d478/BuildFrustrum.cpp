// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "matrix3q.h"
#include "vu0inline.h"

static inline QW UnitDirection(QW direction)
{
    return ScaleByReciprocalX(direction, SqrtX(SquaredLength(direction)));
}

extern "C" void BuildFrustrum(float x, float y, const MATRIX3Q *basis, VECTOR *planes)
{
    VectorHolder sx = VectorHolderFromFloat(x);
    QW direction = UnitDirection(ScaleAddX(basis->row[0], basis->row[1], sx.m_q));
    *(QW *)&planes[0] = CrossProduct(basis->row[2], direction);
    VectorHolder nx = VectorHolderFromFloat(-x);
    direction = UnitDirection(ScaleAddX(basis->row[0], basis->row[1], nx.m_q));
    *(QW *)&planes[1] = CrossProduct(direction, basis->row[2]);
    VectorHolder sy = VectorHolderFromFloat(y);
    direction = UnitDirection(ScaleAddX(basis->row[2], basis->row[0], sy.m_q));
    *(QW *)&planes[2] = CrossProduct(direction, basis->row[1]);
    VectorHolder ny = VectorHolderFromFloat(-y);
    direction = UnitDirection(ScaleAddX(basis->row[2], basis->row[0], ny.m_q));
    *(QW *)&planes[3] = CrossProduct(basis->row[1], direction);
}
