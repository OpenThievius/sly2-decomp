// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "jt.h"
#include "lo.h"
#include "xf.h"
#include "act.h"
#include "ps2inline.h"
#include "vu0inline.h"
extern "C" {
void PredictXfTransform(void *pxfFirst, void *pxfLast, float dt, float *pmat, float *pmatRate);
s128 PosLoWorld(LO *plo);

int FCanJtThrowCarry(JT *pjt)
{
    if (pjt->attachKind == 5 && pjt->field_0x4D4 != 0) {
        MATRIX4 matSource;
        MATRIX4 matPredicted;
        QW posCarried;
        XF *pxf = (XF *)pjt->psourceCarry->Slot32(&matSource);
        PredictXfTransform(pxf, 0, 0.0f, (float *)&matPredicted, 0);
        posCarried = TransformPoint(matSource.row[3], matPredicted.row[0], matPredicted.row[1], matPredicted.row[2], matPredicted.row[3]);
        QW posSource = PosLoWorld(pjt->psourceCarry);
        QW distance = SqrtX(SquaredLength(VectorSub(posSource, posCarried)));
        if (LaneX(distance) > 5.0f)
            return 0;
        if (pjt->stateCarry == 1 && g_2dded0.t < ((ACTVAL *)pjt->pactCarryA)->tGoal)
            return 0;
    }
    return 1;
}
}
