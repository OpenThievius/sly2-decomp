// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "smp.h"
#include "attach.h"
#include "attachpole.h"
#include "phys.h"
struct Locals { QW up; QW curve; QW scaled; QW scratch; float sMax; float sMin; };
extern "C" {
void EvaluateCrvFromU(void *, int, QW *, float);
float GSmooth__FfffP3SMPPf(float, float, float, SMP *, float *);
void AddSoAcceleration(void *, QW);
extern SMP D_002BF700;
extern float g_2dded0[];
}
extern "C" void PresetJtAccelHide__FP2JT(ATTACH *pattach)
{
    if (pattach->kind == 3) {
        ATTACHPOLE *ppole = (ATTACHPOLE *)pattach->ptarget;
        if (ppole->fSwing != 0) {
            Locals l;
            l.up = pattach->pjt->GetVelocityVec();
            EvaluateCrvFromU(ppole, 0, &l.curve, pattach->u);
            QW dotSide = DotProduct(l.curve, pattach->pjt->pphys->dvGravity);
            QW dotUp = DotProduct(l.curve, l.up);
            float dotU = LaneX(dotUp);
            float dotS = LaneX(dotSide);
            GSmooth__FfffP3SMPPf(dotU, ppole->speedMax, g_2dded0[1], &D_002BF700, &l.sMax);
            GSmooth__FfffP3SMPPf(dotU, -ppole->speedMax, g_2dded0[1], &D_002BF700, &l.sMin);
            float sMin = l.sMin;
            float sMax = l.sMax;
            float target = ppole->gGravity * dotS;
            if (target < sMin)
                target = sMin;
            else if (sMax < target)
                target = sMax;
            float delta = target - dotS;
            l.scratch = VectorFromFloat(delta);
            l.scaled = VectorScaleX(l.curve, l.scratch);
            QW accel = l.scaled;
            AddSoAcceleration(pattach->pjt, accel);
        }
    }
}
