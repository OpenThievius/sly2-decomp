// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "murray.h"
#include "asega.h"
#include "vu0inline.h"
extern "C" {
QW func_00204E38(MURRAY *, ASEGA *, float);
}
extern "C" void func_001B90B8(MURRAY *pmurray)
{
    if (pmurray->field_0x1840 == 1 || pmurray->field_0x1840 == 3) {
        ASEGA *panim = (ASEGA *)pmurray->field_0x1030;
        QW vel = func_00204E38(pmurray, panim, panim->tLocal);
        float fNegOne = -1.0f;
        VectorHolder neg = VectorHolderFromFloat(fNegOne);
        pmurray->velGoal = VectorScaleX(vel, neg.m_q);
        pmurray->uTarget = 1.0f;
    }
}
