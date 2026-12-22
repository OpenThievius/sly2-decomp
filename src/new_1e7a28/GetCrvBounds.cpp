// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "crv.h"
#include "xfm.h"
#include "vu0inline.h"

extern "C" void UpdateXfmMatWorld(XFM *);

/* a point through a matrix */
static inline QW TransformPointByMatrix(QW v, const MATRIX4 &matrix)
{
    return TransformPoint(v, matrix.row[0], matrix.row[1], matrix.row[2], matrix.row[3]);
}

/* a direction through a matrix's three rotation rows */
static inline QW TransformByMatrix(QW v, const MATRIX4 &matrix)
{
    return TransformVector(v, matrix.row[0], matrix.row[1], matrix.row[2]);
}

/* the box around the curve in world space: every control point, and for a curve (not a line) the two Bezier control points of each segment */
extern "C" void GetCrvBounds(CRV *pcrv, QW *pposMin, QW *pposMax)
{
    UpdateXfmMatWorld((XFM *)pcrv);
    MATRIX4 *pmat = &((XFM *)pcrv)->matWorld;
    QW posMax = TransformPointByMatrix(pcrv->apos[0], *pmat);
    QW posMin = posMax;
    if (pcrv->crvk == 0) {
        for (int i = 1; i < pcrv->ccv; i++) {
            QW pos = TransformPointByMatrix(pcrv->apos[i], *pmat);
            posMin = VectorMiniXyz(posMin, pos);
            posMax = VectorMaxXyz(posMax, pos);
        }
    } else {
        QW pos = posMax;
        for (int i = 0; i < pcrv->ccv - 1; i++) {
            QW posPrev = pos;
            pos = TransformPointByMatrix(pcrv->apos[i + 1], *pmat);
            float du = pcrv->au[i + 1] - pcrv->au[i];
            QW scale = VectorHolderFromFloat(du * (1.0f / 3.0f)).m_q;
            QW control = ScaleAddX(posPrev, TransformByMatrix(pcrv->field_0x144[i], *pmat), scale);
            posMin = VectorMiniXyz(posMin, control);
            posMax = VectorMaxXyz(posMax, control);
            scale = VectorHolderFromFloat(du * (-1.0f / 3.0f)).m_q;
            control = ScaleAddXScaleFirst(pos, TransformByMatrix(pcrv->field_0x140[i + 1], *pmat), scale);
            posMin = VectorMiniXyz(posMin, control);
            posMax = VectorMaxXyz(posMax, control);
            posMin = VectorMiniXyz(posMin, pos);
            posMax = VectorMaxXyz(posMax, pos);
        }
    }
    *pposMin = posMin;
    *pposMax = posMax;
}
