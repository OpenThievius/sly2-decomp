// SPDX-License-Identifier: GPL-3.0-or-later
#include "tank.h"
extern LM g_lmTankSkill;
struct PO;
extern "C" void InitPo(PO *ppo);
extern "C" void InitTank(TANK *ptank)
{
    InitPo(ptank);
    ptank->lmSkill = g_lmTankSkill;
    ptank->skill = ptank->lmSkill.gMax;
    ptank->lmPan.gMin = -1.5f;
    ptank->lmPan.gMax = 1.5f;
    ptank->lmTilt.gMin = -0.7f;
    ptank->lmTilt.gMax = 0.7f;
    ptank->fRotAct = 1;
    ptank->field_0x1D4 = 1;
    ptank->field_0x1D0 = ptank;
}
