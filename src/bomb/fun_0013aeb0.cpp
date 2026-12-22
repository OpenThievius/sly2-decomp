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

/* a pointer to member function read as the eight bytes that travel in one register */
struct PMF8 { s64 value; } __attribute__((packed));

void PrimeBomb(BOMB *pbomb, float dt);

extern "C" {
void func_001F4F10(SO *);
int FIsBasicDerivedFrom(BASIC *, int);
int func_001C4098(SO *);
int func_0013B1C8(SO *, LO *);
void PrepareBombDetonation(BOMB *, QW, QW);
void QueueSwCallback(SW *, void *, PMFARG, int);
extern SW B_003DD490;
extern const PMF8 D_002A4B10; /* the callback: a virtual member function, vtable index 0x4E */
extern QW g_2a2da0;
}

/* the unit vector along v, or fallback when v is shorter than 0.0001 */
static inline QW NormalizeOr(QW v, QW fallback)
{
    QW length = SqrtX(SquaredLength(v));
    if (LaneX(length) < 0.0001f)
        return fallback;
    return ScaleByReciprocalX(v, length);
}

/* a bomb's slot 58: after SO's, looks for the contact nearest to the bomb that sets it off (any contact, one with a player, or one it can
   stick to, by field_0x150), then primes it there or queues its sticking */
extern "C" void func_0013AEB0(BOMB *pbomb)
{
    func_001F4F10(pbomb);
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
    float sBest = 3.4028235e38f;
    for (OX *pox = pbomb->poxa->first; pox != 0; pox = pox->next) {
        for (XP *pxp = pox->pxp; pxp != 0; pxp = pxp->pxpNext) {
            QW delta = VectorSub(pxp->axpd[0].pos, posBomb);
            float s = LaneX(SqrtX(SquaredLength(delta)));
            if (sBest <= s)
                continue;
            int fTrigger = 0;
            switch (pbomb->field_0x150) {
            case 0:
                fTrigger = 1;
                break;
            case 2: {
                int fNotSelf = pbomb != pxp->axpd[0].psoRoot;
                SO *psoOther = pxp->axpd[1 - fNotSelf].psoRoot;
                if (FIsBasicDerivedFrom(psoOther, 0x32)) {
                    if (func_001C4098(psoOther))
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
                sBest = s;
                pxpBest = pxp;
            }
        }
    }

    if (pxpBest == 0)
        return;
    switch (pbomb->field_0x150) {
    case 0:
    case 2:
        PrepareBombDetonation(pbomb, pxpBest->axpd[0].pos, NormalizeOr(pbomb->GetVelocityVec(), g_2a2da0));
        PrimeBomb(pbomb, 0.0f);
        break;
    case 1: {
        int fNotSelf = pbomb != pxpBest->axpd[0].psoRoot;
        QueueSwCallback(&B_003DD490, pbomb, PMF_ARG(D_002A4B10, D_002A4B10.value), (int)pxpBest->axpd[1 - fNotSelf].pso);
        break;
    }
    }
}
