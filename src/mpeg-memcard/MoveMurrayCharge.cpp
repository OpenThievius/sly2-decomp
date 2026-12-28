// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "murray.h"
#include "asega.h"
#include "vu0inline.h"
extern "C" {
QW VelLoFromAsega(MURRAY *, ASEGA *, float);
}
extern "C" void MoveMurrayCharge(MURRAY *pmurray)
{
    if (pmurray->field_0x1840 == 1 || pmurray->field_0x1840 == 3) {
        ASEGA *pasega = (ASEGA *)pmurray->field_0x1030;
        QW velocity = VelLoFromAsega(pmurray, pasega, pasega->tLocal);
        VectorHolder scale = VectorHolderFromFloat(-1.0f);
        pmurray->velGoal = VectorScaleX(velocity, scale.m_q);
        pmurray->uTarget = 1.0f;
    }
}
