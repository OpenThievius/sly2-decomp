// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "smp.h"
#include "attach.h"
#include "attachpole.h"
#include "phys.h"
#include "clock.h"
struct Locals { QW velocity; QW tangent; QW scaled; QW scale; float accelMax; float accelMin; };
extern "C" {
void EvaluateCrvFromU(void *, int, QW *, float);
float GSmooth__FfffP3SMPPf(float, float, float, SMP *, float *);
void AddSoAcceleration(void *, QW);
extern SMP D_002BF700;
}
/* On a swinging pole, accelerates the player along it at gravity's share, as far as keeping within the pole's top speed allows. */
extern "C" void PresetJtAccelHide__FP2JT(ATTACH *pattach)
{
    if (pattach->kind == 3) {
        ATTACHPOLE *ppole = (ATTACHPOLE *)pattach->ptarget;
        if (ppole->fSwing != 0) {
            Locals l;
            l.velocity = pattach->pjt->GetVelocityVec();
            EvaluateCrvFromU(ppole, 0, &l.tangent, pattach->u);
            QW gravityDot = DotProduct(l.tangent, pattach->pjt->pphys->dvGravity);
            QW velocityDot = DotProduct(l.tangent, l.velocity);
            float speed = LaneX(velocityDot);
            float gravityAlong = LaneX(gravityDot);
            GSmooth__FfffP3SMPPf(speed, ppole->speedMax, g_2dded0.dt, &D_002BF700, &l.accelMax);
            GSmooth__FfffP3SMPPf(speed, -ppole->speedMax, g_2dded0.dt, &D_002BF700, &l.accelMin);
            float accelMin = l.accelMin;
            float accelMax = l.accelMax;
            float accel = ppole->gGravity * gravityAlong;
            if (accel < accelMin)
                accel = accelMin;
            else if (accelMax < accel)
                accel = accelMax;
            l.scale = VectorFromFloat(accel - gravityAlong);
            l.scaled = VectorScaleX(l.tangent, l.scale);
            AddSoAcceleration(pattach->pjt, l.scaled);
        }
    }
}
