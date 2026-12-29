// SPDX-License-Identifier: GPL-3.0-or-later
#include "clq.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "sly2.h"
#include "jt.h"
#include "jtzap.h"
#include "phys.h"
#include "clock.h"

extern "C" {
void AddSoAcceleration(SO *, QW);
void AccelSoTowardPosSpring(SO *pso, QW posTarget, CLQ *pclqPos, QW vTarget, CLQ *pclqV);
extern QW g_2a2dd0;
extern CLQ D_002BFA90;
}

extern "C" void PresetJtAccelZap(JTZAP *pzap)
{
    switch (pzap->state) {
    case 1:
    case 2: {
        SO *pso = (SO *)pzap->pjt;
        QW gravity = pso->pphys->dvGravity;
        VectorHolder scale = VectorHolderFromFloat(-1.0f);
        AddSoAcceleration(pso, VectorScaleX(gravity, scale.m_q));
        AccelSoTowardPosSpring((SO *)pzap->pjt, g_2a2dd0, 0, g_2a2dd0, &D_002BFA90);
        break;
    }
    case 5:
    case 0xB: {
        SO *pso = (SO *)pzap->pjt;
        float accel[4];
        float velocity[4];
        QW gravity = pso->pphys->dvGravity;
        VectorHolder scale = VectorHolderFromFloat(-1.0f);
        AddSoAcceleration(pso, VectorScaleX(gravity, scale.m_q));
        velocity[2] = 0.0f;
        velocity[1] = 0.0f;
        velocity[0] = 0.0f;
        JT *pjt = pzap->pjt;
        if (((float *)&pjt->velGoal)[2] != velocity[2])
            velocity[2] = LaneZ(pjt->GetVelocityVec());
        AccelSoTowardPosSpring((SO *)pzap->pjt, g_2a2dd0, 0, *(QW *)velocity, &D_002BFA90);
        JT *pjtGoal = pzap->pjt;
        if (((float *)&pjtGoal->velGoal)[2] != 0.0f) {
            accel[2] = accel[1] = accel[0] = 0.0f;
            accel[2] = (-((float *)&pjtGoal->velGoal)[2] - velocity[2]) / g_2dded0.dt;
            AddSoAcceleration((SO *)pjtGoal, *(QW *)accel);
        }
        break;
    }
    }
}
