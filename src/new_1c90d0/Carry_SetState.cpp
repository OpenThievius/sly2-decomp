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
#include "types.h"
struct CONSTR;

extern "C" {
struct ACT1;
void ReleaseAct(ACT **ppact);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
struct LO;
s128 PosLoWorld(LO *plo);
void FindCrvClosestPointAll(CRV *pcrv, QW pos, CONSTR *pconstr, QW *pposClosest, QW *pnormTangentClosest, float *pu, float *ps);
struct LO;
CARRYANCHOR *PloFindCarryAnchor(JT *pjt, LO *ploContext);
QW GetXfDofValue(XF *pxf, MATRIX4 *pmat);
ACT1 *CreateXfAct1(ALO *palo, XF *pxf, int priority, int xfk, int mode, QW posTarget);
void ReblendAsegbl(ASEGBL *pasegbl);
void QueueSwCallbackOnce(void *, JT *, PMFARG, void *);
extern SW g_sw;
extern const PMFCONSTANT g_2a77c8; /* a pointer to Carry_UpdateReach_thunk */
}

/* Puts the carry part in a state. 0 and 1 classify the object it reaches for (a curve, an anchor or neither), start the two reach animations at
   equal weights and queue Carry_UpdateReach_thunk; -1 lets the object go. */
extern "C" void Carry_SetState(CARRYPART *pcarry, int state)
{
    if (state == pcarry->state)
        return;
    if (pcarry->state == CARRYTHROWS_TurnRight) {
        ReleaseAct((ACT **)&pcarry->act94);
        ReleaseAct((ACT **)&pcarry->act9C);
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
            LO *ploAnchor = PloFindCarryAnchor(pcarry->pjt, pcarry->plo);
            if (ploAnchor) {
                pcarry->ploAnchor = ploAnchor;
                pcarry->kind = CARRYKIND_ANCHOR;
            }
        }
        if (pcarry->kind == CARRYKIND_ANCHOR)
            pcarry->actLook = CreateXfAct1((ALO *)pcarry->pjt, pcarry->pxfSource, 5, 7, 3, GetXfDofValue(pcarry->pxfSource, &pcarry->pxfSource->mat));
        pcarry->ablend[1].g = pcarry->ablend[0].g = 0.5f;
        ReblendAsegbl((ASEGBL *)pcarry->pasegbl);
        QueueSwCallbackOnce(&g_sw, pcarry->pjt, PMF_ARG(g_2a77c8, g_2a77c8.value), pcarry);
        break;
    case -1:
        ReleaseAct((ACT **)&pcarry->actLook);
        pcarry->kind = CARRYKIND_NONE;
        pcarry->plo = 0;
        pcarry->sPath = 0.0f;
        pcarry->ploAnchor = 0;
        break;
    }
}
