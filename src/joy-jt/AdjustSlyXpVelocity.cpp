// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "so.h"
#include "sly.h"
#include "xp.h"
extern "C" {
struct STEP;
void AdjustStepXpVelocity(STEP *pstep, XP *pxp, int ixpd);
struct LO;
s128 PosLoWorld(LO *plo);
}
extern "C" void AdjustSlyXpVelocity(SLY *pjt, XP *pxp, int ixpd)
{
    AdjustStepXpVelocity(pjt, pxp, ixpd);
    XPD *pxpd = &pxp->axpd[ixpd];
    SO *pso = pxpd->pso;
    if (pso == pjt) {
        QW velocity = pxpd->vel;
        QW omega = pso->Slot34();
        QW position = pxpd->pos;
        QW offset = VectorSub(position, PosLoWorld(pso));
        pxpd->vel = VectorSub(velocity, CrossProduct(omega, offset));
    }
}
