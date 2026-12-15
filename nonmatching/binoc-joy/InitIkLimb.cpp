// SPDX-License-Identifier: GPL-3.0-or-later
#include "xf.h"
#include "vu0inline.h"
#include "ps2inline.h"
struct IKLIMB {
    XF *xf0;
    XF *pxfUpper;
    XF *pxfLower;
    XF *pxfEnd;
    MATRIX4 matUpper;
    MATRIX4 matLower;
    QW normal;
    QW posTarget;
    QW posEffector;
    float lengthUpper;
    float lengthLower;
    float angle;
};
extern "C" float RadBetweenVectors__FP6VECTORN20(QW, QW, QW *);
extern "C" QW ConvertXfVec(int, XF *, QW);
extern "C" void InitIkLimb(IKLIMB *limb)
{
    limb->matUpper = limb->pxfUpper->mat;
    limb->matLower = limb->pxfLower->mat;
    MATRIX4 *lower = &limb->pxfLower->matWorld;
    MATRIX4 *end = &limb->pxfEnd->matWorld;
    QW target = TransformPoint(limb->posEffector, lower->row[0], lower->row[1], lower->row[2], end->row[3]);
    QW upper = VectorSub(lower->row[3], limb->pxfUpper->matWorld.row[3]);
    QW lowerDirection = VectorSub(target, lower->row[3]);
    limb->lengthUpper = LaneX(SqrtX(SquaredLength(upper)));
    limb->lengthLower = LaneX(SqrtX(SquaredLength(lowerDirection)));
    limb->angle = RadBetweenVectors__FP6VECTORN20(upper, lowerDirection, &limb->normal);
    limb->normal = ConvertXfVec(0, limb->pxfUpper->pxfParent, limb->normal);
}
