// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
extern "C" {
extern QW g_2a2da0;
QW GetPerpendicularVector(QW vector);
float acosf(float);

float RadBetweenVectors__FP6VECTORN20(QW first, QW second, QW *paxis)
{
    QW lengthFirst = SqrtX(SquaredLength(first));
    float lengthFirstValue = LaneX(lengthFirst);
    QW lengthSecond = SqrtX(SquaredLength(second));
    float lengthSecondValue = LaneX(lengthSecond);
    if (lengthFirstValue < 0.0001f || lengthSecondValue < 0.0001f) {
        if (paxis != 0)
            *paxis = g_2a2da0;
        return 0.0f;
    }
    if (paxis != 0) {
        QW cross = CrossProduct(first, second);
        QW crossLength = SqrtX(SquaredLength(cross));
        float crossLengthValue = LaneX(crossLength);
        if (0.00000001f < crossLengthValue) {
            VectorHolder reciprocal = VectorHolderFromWord(VectorWordX(crossLength));
            cross = ScaleByReciprocalX(cross, reciprocal.m_q);
        } else {
            cross = GetPerpendicularVector(first);
        }
        *paxis = cross;
    }
    return acosf(LaneX(DotProduct(first, second)) / (lengthFirstValue * lengthSecondValue));
}
}
