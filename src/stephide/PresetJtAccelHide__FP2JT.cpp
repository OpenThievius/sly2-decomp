// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "smp.h"
#include "attach.h"
#include "attachpole.h"
#include "phys.h"
#include "clock.h"
struct HIDEACCEL { QW velocity; QW tangent; QW scaled; QW scale; float accelMax; float accelMin; };
extern "C" {
void EvaluateCrvFromU(CRV *pcrv, float u, QW *ppos, QW *pnormTangent);
float GSmooth__FfffP3SMPPf(float, float, float, SMP *, float *);
struct SO;
void AddSoAcceleration(SO *pso, QW dv);
extern SMP D_002BF700;
}
/* On a swinging pole, adds the acceleration that makes gravity's pull along the pole count gGravity times, limited so that the speed
   along it stays within speedMax. */
extern "C" void PresetJtAccelHide__FP2JT(ATTACH *pattach)
{
    if (pattach->kind == 3) {
        ATTACHPOLE *ppole = (ATTACHPOLE *)pattach->ptarget;
        if (ppole->fSwing != 0) {
            HIDEACCEL l;
            l.velocity = pattach->pjt->GetVelocityVec();
            EvaluateCrvFromU(ppole, pattach->u, 0, &l.tangent);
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
