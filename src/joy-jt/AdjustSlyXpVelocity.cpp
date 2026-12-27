// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "so.h"
#include "sly.h"
#include "xp.h"
extern "C" {
void AdjustStepXpVelocity(void *, XP *, int);
QW PosLoWorld(void *);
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
