// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "crv.h"
#include "xfm.h"
#include "ps2inline.h"
#include "vu0inline.h"

/* a direction through a matrix's three rotation rows */
static inline QW TransformDirectionByMatrix(QW v, const MATRIX4 &matrix)
{
    return TransformVector(v, matrix.row[0], matrix.row[1], matrix.row[2]);
}

/* the distance from the curve's origin to the farthest control point, the Bezier ones included */
extern "C" float SRadiusCrv(CRV *pcrv)
{
    UpdateXfmMatWorld((XFM *)pcrv);
    float sSquared = 0.0f;
    if (pcrv->crvk == 0) {
        for (int i = 0; i < pcrv->ccv; i++) {
            QW pos = TransformDirectionByMatrix(pcrv->apos[i], ((XFM *)pcrv)->matWorld);
            float s = LaneXMoved(DotProduct(pos, pos));
            if (sSquared < s)
                sSquared = s;
        }
    } else {
        QW pos = TransformDirectionByMatrix(pcrv->apos[0], ((XFM *)pcrv)->matWorld);
        sSquared = LaneXMoved(DotProduct(pos, pos));
        for (int i = 0; i < pcrv->ccv - 1; i++) {
            QW posPrev = pos;
            QW posNext = TransformDirectionByMatrix(pcrv->apos[i + 1], ((XFM *)pcrv)->matWorld);
            pos = VectorCopy(posNext);
            float du = pcrv->au[i + 1] - pcrv->au[i];
            QW scale = VectorHolderFromFloat(du * (1.0f / 3.0f)).m_q;
            QW control = ScaleAddX(posPrev, TransformDirectionByMatrix(pcrv->field_0x144[i], ((XFM *)pcrv)->matWorld), scale);
            float s = LaneXMoved(DotProduct(control, control));
            if (sSquared < s)
                sSquared = s;
            scale = VectorHolderFromFloat(du * (-1.0f / 3.0f)).m_q;
            control = ScaleAddX(posNext, TransformDirectionByMatrix(pcrv->field_0x140[i + 1], ((XFM *)pcrv)->matWorld), scale);
            s = LaneXMoved(DotProduct(control, control));
            if (sSquared < s)
                sSquared = s;
            s = LaneXMoved(DotProduct(pos, pos));
            if (sSquared < s)
                sSquared = s;
        }
    }
    return Sqrt(sSquared);
}
