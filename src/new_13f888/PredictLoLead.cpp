// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "lo.h"
#include "ps2inline.h"
#include "vu0inline.h"

// the 0x30-byte lead the player's goals pass (JT::PredictLead)
struct LEAD {
    s32 kind;
    f32 radiusA;
    f32 radiusB;
    u8 unknown_0xC[0x4];
    QW posPredicted;
    QW velocityHorizontal;
};

extern QW g_2a2dc0;
QW PosLoWorld(LO *plo);

union VU_SCALE { QW q; VECTOR v; };

void PredictLoLead(LO *plo, LEAD *plead, float dt)
{
    VU_SCALE scale;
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
