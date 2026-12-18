// SPDX-License-Identifier: GPL-3.0-or-later
#include "crv.h"
#include "vu0inline.h"
#include "ps2inline.h"
extern "C" void EvaluateBezierPos__FfffP6VECTORN63(float, float, float, QW, QW, QW, QW, QW *, QW *, QW *);
extern "C" void FillCrvcCache(CRV *crv, int index)
{
    if (crv->field_0x148 == index)
        return;
    QW *rows = crv->arowCurve;
    QW start = TransformPoint(crv->apos[index], rows[0], rows[1], rows[2], rows[3]);
    QW end = TransformPoint(crv->apos[index + 1], rows[0], rows[1], rows[2], rows[3]);
    QW tangent0 = TransformVector(crv->field_0x144[index], rows[0], rows[1], rows[2]);
    QW tangent1 = TransformVector(crv->field_0x140[index + 1], rows[0], rows[1], rows[2]);
    float duration = crv->au[index + 1] - crv->au[index];
    QW previous, point;
    crv->mpisamps[0] = 0.0f;
    for (int i = 0; i < 11; i++) {
        EvaluateBezierPos__FfffP6VECTORN63(duration, (float)i * 0.1f * duration, 1.0f,
                                          start, tangent0, end, tangent1, &point, 0, 0);
        if (i > 0) {
            float distance = LaneX(SqrtX(SquaredLength(VectorSub(previous, point))));
            crv->mpisamps[i] = crv->mpisamps[i - 1] + distance;
        }
        previous = point;
    }
    crv->field_0x148 = index;
}
