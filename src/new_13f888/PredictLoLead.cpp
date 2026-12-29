// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "lo.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "vectorquad.h"
#include "lead.h"

extern QW g_2a2dc0;
extern "C" s128 PosLoWorld(LO *plo);

extern "C" void PredictLoLead(LO *plo, LEAD *plead, float dt)
{
    VECTORQUAD scale;
    QW velocity = plo->GetVelocityVec();
    QW up = g_2a2dc0;
    velocity = VectorSub(velocity, VectorScaleX(up, DotProduct(velocity, up)));
    QW pos = PosLoWorld(plo);
    scale.q = VectorFromFloat(dt);
    plead->radiusA = 150.0f;
    plead->radiusB = 75.0f;
    plead->posPredicted = ScaleAddX(pos, velocity, scale.q);
    plead->kind = 0;
    plead->velocityHorizontal = velocity;
}
