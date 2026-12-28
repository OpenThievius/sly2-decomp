// SPDX-License-Identifier: GPL-3.0-or-later
#include "murray.h"
#include "phys.h"
#include "ps2inline.h"
#include "vu0inline.h"
extern "C" void AddSoAcceleration(SO *, QW);
extern QW g_2a2dc0;
extern float D_002C09A4;

extern "C" void PresetMurrayFlopAccel(MURRAY *pmurray)
{
    switch (pmurray->field_0x13D8) {
    case 0: {
        QW gravity = pmurray->pphys->dvGravity;
        AddSoAcceleration(pmurray, VectorScaleX(gravity, VectorHolderFromFloat(-1.0f).m_q));
    }
    case 1: {
        QW velocity = pmurray->GetVelocityVec();
        VectorHolder damp = VectorHolderFromMemory(D_002C09A4);
        QW dv = VectorSub(VectorScaleX(pmurray->velGoal, VectorHolderFromFloat(-1.0f).m_q), velocity);
        QW up = g_2a2dc0;
        QW dvUp = VectorScaleX(up, DotProduct(dv, up));
        AddSoAcceleration(pmurray, VectorScaleX(VectorSub(dv, dvUp), damp.m_q));
        break;
    }
    case 2:
        break;
    }
}
