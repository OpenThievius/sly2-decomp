// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "xf.h"
#include "so.h"
#include "clq.h"
#include "ps2inline.h"
#include "vu0inline.h"

union VU_SCALE { QW q; VECTOR v; };
extern "C" QW PosLoWorld(void *);
extern "C" QW ConvertXfVec(int, XF *, QW);
extern "C" float g_2dded4;

void AccelSoTowardPosSpring(SO *pso, QW posTarget, CLQ *pclqPos, QW vTarget, CLQ *pclqV)
{
    XF *pxf = pso->pxfLinear;
    if (pclqPos != 0) {
        QW delta = VectorSub(posTarget, PosLoWorld(pso));
        float length = LaneX(SqrtX(SquaredLength(delta)));
        if (0.0001f < length) {
            float scale = pclqPos->g2 * length + pclqPos->g1 + pclqPos->g0 / length;
            VU_SCALE scaleHolder;
            scaleHolder.q = QuadFromFloat(scale);
            VU_SCALE copy = scaleHolder;
            QW before = pxf->accelQ;
            QW converted = ConvertXfVec(0, pxf->pxfParent, delta);
            pxf->accelQ = ScaleAddX(before, converted, scaleHolder.q);
        }
    }
    if (pclqV != 0) {
        QW delta = VectorSub(vTarget, pso->GetVelocityVec());
        float length = LaneX(SqrtX(SquaredLength(delta)));
        if (0.0001f < length) {
            float scale = pclqV->g2 * length + pclqV->g1 + pclqV->g0 / length;
            float cap = 1.0f / g_2dded4;
            if (cap < scale)
                scale = cap;
            VU_SCALE scaleHolder;
            VU_SCALE copy = scaleHolder;
            scaleHolder.q = QuadFromFloat(scale);
            QW before = pxf->accelQ;
            QW converted = ConvertXfVec(0, pxf->pxfParent, delta);
            pxf->accelQ = ScaleAddX(before, converted, scaleHolder.q);
        }
    }
}
