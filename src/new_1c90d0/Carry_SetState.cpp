// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "crv.h"
#include "jt.h"
#include "pmfarg.h"
#include "sw.h"
#include "xf.h"
#include "carrypart.h"
#include "carrythrow.h"
#include "so.h"
struct CONSTR;

extern "C" {
void func_0012E460(void *);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
struct LO;
s128 PosLoWorld(LO *plo);
void FindCrvClosestPointAll(CRV *pcrv, QW pos, CONSTR *pconstr, QW *pposClosest, QW *pnormTangentClosest, float *pu, float *ps);
struct LO;
CARRYANCHOR *func_001CCA40(JT *pjt, LO *ploContext);
QW GetXfDofValue(XF *, const MATRIX4 *);
void *func_0012DC18(JT *, XF *, int, int, int, QW);
void ReblendAsegbl(ASEGBL *pasegbl);
void QueueSwCallbackOnce(void *, JT *, PMFARG, void *);
extern SW B_003DD490;
extern const PMFCONSTANT g_2a77c8; /* a pointer to Carry_UpdateReach_thunk */
}

/* Puts the carry part in a state. 0 and 1 classify the object it reaches for (a curve, an anchor or neither), start the two reach animations at
   equal weights and queue Carry_UpdateReach_thunk; -1 lets the object go. */
extern "C" void Carry_SetState(CARRYPART *pcarry, int state)
{
    if (state == pcarry->state)
        return;
    if (pcarry->state == CARRYTHROWS_TurnRight) {
        func_0012E460(&pcarry->act94);
        func_0012E460(&pcarry->act9C);
    }
    pcarry->state = state;
    pcarry->tState = g_2dded0.t;
    switch (state) {
    case CARRYTHROWS_Hold:
    case CARRYTHROWS_TurnRight:
        pcarry->kind = CARRYKIND_OBJECT;
        pcarry->ploAnchor = pcarry->plo;
        if (FIsBasicDerivedFrom(pcarry->plo, 0xA)) {
            CRV *pcrv = (CRV *)pcarry->plo;
            FindCrvClosestPointAll(pcrv, PosLoWorld(pcarry->pjt), 0, 0, 0, 0, &pcarry->sPath);
            pcarry->kind = CARRYKIND_CURVE;
        } else if (FIsBasicDerivedFrom(pcarry->plo, 0x14) && (((CARRYANCHOR *)pcarry->plo)->grfPlayers & pcarry->pjt->field_0x1000)) {
            pcarry->kind = CARRYKIND_ANCHOR;
        } else if (FIsBasicDerivedFrom(pcarry->plo, CID_SO)) {
            LO *ploAnchor = func_001CCA40(pcarry->pjt, pcarry->plo);
            if (ploAnchor) {
                pcarry->ploAnchor = ploAnchor;
                pcarry->kind = CARRYKIND_ANCHOR;
            }
        }
        if (pcarry->kind == CARRYKIND_ANCHOR)
            pcarry->actLook = func_0012DC18(pcarry->pjt, pcarry->pxfSource, 5, 7, 3, GetXfDofValue(pcarry->pxfSource, &pcarry->pxfSource->mat));
        pcarry->ablend[1].g = pcarry->ablend[0].g = 0.5f;
        ReblendAsegbl((ASEGBL *)pcarry->pasegbl);
        QueueSwCallbackOnce(&B_003DD490, pcarry->pjt, PMF_ARG(g_2a77c8, g_2a77c8.value), pcarry);
        break;
    case -1:
        func_0012E460(&pcarry->actLook);
        pcarry->kind = CARRYKIND_NONE;
        pcarry->plo = 0;
        pcarry->sPath = 0.0f;
        pcarry->ploAnchor = 0;
        break;
    }
}
