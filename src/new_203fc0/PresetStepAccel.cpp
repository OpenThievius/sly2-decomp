// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "step.h"
#include "xf.h"
#include "clock.h"

/* a smoothing block: the fast speed, the slow speed and the time between them */
struct SMP {
    f32 svFast, svSlow, dtFast;
};

extern "C" {
void AddSoGravityAcceleration(SO *);
void AccelSoTowardMatSmooth__FP2SOfP7MATRIX3P3SMP(SO *, MATRIX3Q *, SMP *);

/* PresetStepAccel (slot 70): gravity, then the turn toward the heading (fLock 0) or the push toward the locked velocity (fLock 1) */
void PresetStepAccel(STEP *pstep)
{
    AddSoGravityAcceleration(pstep);
    switch (pstep->fLock) {
    case 0: {
        SMP smp;
        smp.svFast = pstep->smpSpin[0] * pstep->field_0x200;
        smp.svSlow = pstep->smpSpin[1] * pstep->field_0x200;
        smp.dtFast = pstep->smpSpin[2];
        AccelSoTowardMatSmooth__FP2SOfP7MATRIX3P3SMP(pstep, &pstep->matHeading, &smp);
        break;
    }
    case 1: {
        XF *pxf = pstep->pxfAngular;
        pxf->accelQ = VectorAdd(pxf->accelQ, ScaleByReciprocalX(VectorSub(pstep->velLock, pxf->vel), VectorHolderFromMemory(g_2dded0.dt).m_q));
        break;
    }
    case -1:
        break;
    }
}
}
