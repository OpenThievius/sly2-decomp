// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "step.h"
#include "xf.h"
struct SMP { float a, b, c, d; };
extern "C" {
void AddSoGravityAcceleration(STEP *);
void AccelSoTowardMatSmooth__FP2SOfP7MATRIX3P3SMP(STEP *, float, MATRIX3 *, SMP *);
extern u32 g_2dded4;
}
extern "C" void PresetStepAccel(STEP *pstep)
{
    SMP smp;
    float spinDt;  // retail passes $f12 as it was left by AddSoGravityAcceleration's call: no honest C names it
    AddSoGravityAcceleration(pstep);
    switch (pstep->fLock) {
    case 0:
        smp.a = pstep->smpSpin[0] * pstep->field_0x200;
        smp.b = pstep->smpSpin[1] * pstep->field_0x200;
        smp.c = pstep->smpSpin[2];
        AccelSoTowardMatSmooth__FP2SOfP7MATRIX3P3SMP(pstep, spinDt, (MATRIX3 *)&pstep->matHeading, &smp);
        break;
    case 1: {
        XF *pxf = pstep->pxfAngular;
        VectorHolder rateHolder = VectorHolderFromWord(g_2dded4);
        QW scaled = ScaleByReciprocalX(VectorSub(pstep->velLock, pxf->vel), rateHolder.m_q);
        pxf->accelQ = VectorAdd(pxf->accelQ, scaled);
        break; }
    case -1: break;
    }
}
