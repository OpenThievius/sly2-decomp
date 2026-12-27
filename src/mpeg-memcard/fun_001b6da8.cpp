// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "murray.h"
#include "asega.h"
#include "clock.h"
#include "wkr.h"
#include "xp.h"

extern "C" {
void FreeSwMqList__FP2SWP2MQ(void *, XP *);
int PaloFindWkrAbsorber(SO *, int);
struct SO *PaloAbsorbWkr(WKR *);
float *PeaFindAsegLabel(void *, int);
void RetractAsega(void *);
void SeekAsega(void *, int, float, float);
}
extern char B_003DD490;
extern float D_002C09A8;
extern QW g_2a2dc0;

extern "C" void func_001B6DA8(MURRAY *pmurray, int state)
{
    if (pmurray->field_0x13D8 == state)
        return;
    if (pmurray->field_0x13D8 == -1) {
        VECTOR *pvelGoal = (VECTOR *)&pmurray->velGoal;
        pvelGoal->z = 0.0f;
        pvelGoal->y = 0.0f;
        pvelGoal->x = 0.0f;
    }
    pmurray->field_0x13D8 = state;
    pmurray->field_0x13DC = g_2dded0.t;
    switch (state) {
    case 0:
        break;
    case -1:
        FreeSwMqList__FP2SWP2MQ(&B_003DD490, pmurray->field_0x13E4);
        pmurray->field_0x13E4 = 0;
        break;
    case 1: {
        QW velocity = pmurray->GetVelocityVec();
        QW axis = g_2a2dc0;
        QW dot = DotProduct(velocity, axis);
        QW velocityFlat = VectorSub(velocity, VectorScaleX(axis, dot));
        VectorHolder speedUp = VectorHolderFromMemory(D_002C09A8);
        QW velocityNew = ScaleAddX(velocityFlat, axis, speedUp.m_q);
        pmurray->Slot35(velocityNew);
        pmurray->field_0x131C = g_2dded0.t;
        break;
    }
    case 2: {
        WKR wkr;
        VECTOR *pvelGoal = (VECTOR *)&pmurray->velGoal;
        pvelGoal->z = 0.0f;
        pvelGoal->y = 0.0f;
        pvelGoal->x = 0.0f;
        for (XP *pxp = pmurray->field_0x13E4; pxp; pxp = pxp->pxpNext) {
            int fOther = pxp->axpd[0].psoRoot != pmurray;
            XPD *pxpdOther = &pxp->axpd[1 - fOther];
            XPD *pxpdSelf = &pxp->axpd[fOther];
            int ploAbsorber = PaloFindWkrAbsorber(pxpdOther->pso, 4);
            if (ploAbsorber) {
                memset(&wkr, 0, sizeof(wkr));
                wkr.psoSource = pmurray;
                wkr.ppartSource = pxpdSelf->pgeom;
                wkr.ploTarget = (LO *)ploAbsorber;
                wkr.grftak = 4;
                wkr.damage = -0x14;
                wkr.pos = pxpdOther->pos;
                wkr.vel = pxpdSelf->vel;
                PaloAbsorbWkr(&wkr);
            }
        }
        FreeSwMqList__FP2SWP2MQ(&B_003DD490, pmurray->field_0x13E4);
        pmurray->field_0x13E4 = 0;
        float *ptLabel = PeaFindAsegLabel(((ASEGA *)pmurray->field_0x1030)->paseg, 0x1A5);
        if (ptLabel)
            SeekAsega(pmurray->field_0x1030, 0, *ptLabel, 1.0f);
        else
            RetractAsega(pmurray->field_0x1030);
        break;
    }
    }
}
