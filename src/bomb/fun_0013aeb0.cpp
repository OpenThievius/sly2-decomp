// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "bomb.h"
#include "geom.h"
#include "oxa.h"
#include "xp.h"
#include "pmfarg.h"
#include "sw.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "vectorops.h"
#include "bomb_api.h"
#include "po.h"

void PrimeBomb(BOMB *pbomb, float dt);

extern "C" {
void QueueSoContactCallback(SO *);
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
int FPoHasVjoyMode(SO *);
int func_0013B1C8(SO *, LO *);
void QueueSwCallback(SW *, void *, PMFARG, int);
extern SW g_sw;
extern const PMFCONSTANT D_002A4B10; /* the method a sticky bomb queues for the object it sticks to */
extern QW g_2a2da0;
}

/* Looks for the contact nearest to the bomb that sets it off (any contact, one with an object of class 0x32 that FPoHasVjoyMode accepts, or
   one it can stick to, by field_0x150), then primes it there or queues its sticking. */
extern "C" void func_0013AEB0(BOMB *pbomb)
{
    QueueSoContactCallback(pbomb);
    switch (pbomb->field_0x150) {
    case 0:
    case 2:
        if (pbomb->field_0x174 != 0)
            return;
        break;
    case 1:
        if (pbomb->field_0x1E4 == 0)
            return;
        if (pbomb->field_0x1E8 != 0)
            return;
        break;
    }

    QW posBomb = pbomb->ageom->matWorld.row[3];
    XP *pxpBest = 0;
    float distanceBest = 3.4028235e38f;
    for (OX *pox = pbomb->poxa->first; pox != 0; pox = pox->next) {
        for (XP *pxp = pox->pxp; pxp != 0; pxp = pxp->pxpNext) {
            QW delta = VectorSub(pxp->axpd[0].pos, posBomb);
            float distance = LaneX(SqrtX(SquaredLength(delta)));
            if (distanceBest <= distance)
                continue;
            int fTrigger = 0;
            switch (pbomb->field_0x150) {
            case 0:
                fTrigger = 1;
                break;
            case 2: {
                int fNotSelf = pbomb != pxp->axpd[0].psoRoot;
                SO *psoOther = pxp->axpd[1 - fNotSelf].psoRoot;
                if (FIsBasicDerivedFrom(psoOther, CID_PO)) {
                    if (FPoHasVjoyMode(psoOther))
                        fTrigger = 1;
                }
                break;
            }
            case 1: {
                int fNotSelf = pbomb != pxp->axpd[0].psoRoot;
                if (func_0013B1C8(pbomb, pxp->axpd[1 - fNotSelf].pso))
                    fTrigger = 1;
                break;
            }
            }
            if (fTrigger) {
                distanceBest = distance;
                pxpBest = pxp;
            }
        }
    }

    if (pxpBest == 0)
        return;
    switch (pbomb->field_0x150) {
    case 0:
    case 2:
        PrepareBombDetonation(pbomb, pxpBest->axpd[0].pos, UnitVectorOr(pbomb->GetVelocityVec(), g_2a2da0));
        PrimeBomb(pbomb, 0.0f);
        break;
    case 1: {
        int fNotSelf = pbomb != pxpBest->axpd[0].psoRoot;
        QueueSwCallback(&g_sw, pbomb, PMF_ARG(D_002A4B10, D_002A4B10.value), (int)pxpBest->axpd[1 - fNotSelf].pso);
        break;
    }
    }
}
