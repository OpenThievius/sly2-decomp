#include "sly2.h"
#include "vu0inline.h"
#include "ps2inline.h"
struct CARRY { char pad0[4]; int state; char pad1[0xE0 - 8]; QW anchor; };
extern float g_2c4108;
extern int g_2c410c;
extern char g_2ddfa0[];
extern QW g_2a2dd0;
extern "C" void CarryThrow_AdjustCameraGoal(CARRY *pcarry, char *pcam)
{
    union VU_SCALE { QW q; VECTOR v; } scale;
    float back = g_2c4108;
    char *axisBase = g_2ddfa0;
    QW *camera = (QW *)(pcam + 0x10);
    scale.q = VectorFromFloat(back);
    *camera = ScaleAddX(*camera, *(QW *)(axisBase + 0x10), scale.q);
    int state = pcarry->state;
    if (state < 7) {
        if (state >= 4) {
            float nback = -back;
            VectorHolder negativeOne = VectorHolderFromFloat(-1.0f);
            VectorHolder backward = VectorHolderFromFloat(nback);
            scale.v.z = 0;
            scale.q = ScaleAddTwoX(pcarry->anchor, *camera, negativeOne.m_q, *(QW *)(axisBase + 0x10), backward.m_q);
            VectorHolder reach = VectorHolderFromWord(g_2c410c);
            float eps = 0.0001f;
            QW offset = scale.q;
            float len = LaneX(SqrtX(SquaredLength(offset)));
            QW fallback = g_2a2dd0;
            QW direction;
            if (len < eps)
                direction = fallback;
            else
                direction = ScaleByReciprocalX(offset, SqrtX(SquaredLength(offset)));
            *(QW *)(pcam + 0x20) = VectorScaleX(direction, reach.m_q);
        }
    }
}
