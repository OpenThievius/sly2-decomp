// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "xf.h"
#include "so.h"
#include "clq.h"
#include "clock.h"
#include "ps2inline.h"
#include "vu0inline.h"

#define SPRING_ERROR_MIN 0.0001f // a smaller error is left alone

struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" QW ConvertXfVec(XF *pxfFrom, XF *pxfTo, QW vec);

extern "C" void AccelSoTowardPosSpring(SO *pso, QW posTarget, CLQ *pclqPos, QW vTarget, CLQ *pclqV)
{
    XF *pxf = pso->pxfLinear;
    if (pclqPos != 0) {
        QW delta = VectorSub(posTarget, PosLoWorld(pso));
        float length = LaneX(SqrtX(SquaredLength(delta)));
        if (length > SPRING_ERROR_MIN) {
            float scale = pclqPos->g2 * length + pclqPos->g1 + pclqPos->g0 / length;
            QW accel = pxf->accelQ;
            VectorHolder holder = VectorHolderMoveFloat(scale);
            QW dposLocal = ConvertXfVec(0, pxf->pxfParent, delta);
            pxf->accelQ = ScaleAddXScaleFirst(accel, dposLocal, holder.m_q);
        }
    }
    if (pclqV != 0) {
        QW delta = VectorSubByReference(vTarget, pso->GetVelocityVec());
        float length = LaneX(SqrtX(SquaredLength(delta)));
        if (length > SPRING_ERROR_MIN) {
            float scale = pclqV->g2 * length + pclqV->g1 + pclqV->g0 / length;
            float cap = 1.0f / g_2dded0.dt;
            if (cap < scale)
                scale = cap;
            QW accel = pxf->accelQ;
            VectorHolder holder = VectorHolderMoveFloat(scale);
            QW dposLocal = ConvertXfVec(0, pxf->pxfParent, delta);
            pxf->accelQ = ScaleAddXScaleFirst(accel, dposLocal, holder.m_q);
        }
    }
}
