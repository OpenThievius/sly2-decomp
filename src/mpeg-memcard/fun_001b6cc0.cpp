// SPDX-License-Identifier: GPL-3.0-or-later
#include "murray.h"
#include "phys.h"
#include "ps2inline.h"
#include "vu0inline.h"
extern "C" void AddSoAcceleration(SO *, QW);
extern QW g_2a2dc0;
extern float D_002C09A4;

void func_001B6CC0(MURRAY *self)
{
    switch (self->field_0x13D8) {
    case 0: {
        QW gravity = self->pphys->dvGravity;
        AddSoAcceleration(self, VectorScaleX(gravity, VectorHolderFromFloat(-1.0f).m_q));
    }
    case 1: {
        QW current = self->GetVelocityVec();
        VectorHolder damp = VectorHolderFromMemory(D_002C09A4); // retail: lw rX,off(rY); qmtc2.ni rX
        QW away = VectorSub(VectorScaleX(self->velGoal, VectorHolderFromFloat(-1.0f).m_q), current);
        QW up = g_2a2dc0;
        QW along = VectorScaleX(up, DotProduct(away, up));
        AddSoAcceleration(self, VectorScaleX(VectorSub(away, along), damp.m_q));
        break;
    }
    case 2:
        break;
    }
}
