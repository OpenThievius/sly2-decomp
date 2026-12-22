// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "crv.h"
#include "jt.h"
#include "pmfarg.h"
#include "sw.h"
#include "xf.h"
#include "carrypart.h"

/* an object of class 0x14, which a carry can hang on: its mask of the players that may (func_001CCA40 tests the same word) */
struct CARRYANCHOR : LO {
    u8 unknown_0x50[0x90];
    /* 0xE0 */ u32 grfPlayers;
};

/* a pointer to member function read whole, as the 8-byte value QueueSwCallbackOnce takes (pmfarg.h) */
struct PMFVALUE { s64 v; } __attribute__((packed));

extern "C" {
void func_0012E460(void *);
int FIsBasicDerivedFrom(void *, int);
QW PosLoWorld(LO *);
void FindCrvClosestPointAll(CRV *pcrv, QW pos, void *pfn, QW *pposClosest, QW *pnormal, float *pu, float *ps);
LO *func_001CCA40(JT *, LO *);
QW GetXfDofValue(XF *, const MATRIX4 *);
void *func_0012DC18(JT *, XF *, int, int, int, QW);
void ReblendAsegbl(void *);
void QueueSwCallbackOnce(void *, JT *, PMFARG, void *);
extern SW B_003DD490;
extern const PMFVALUE g_2a77c8; /* a pointer to Carry_UpdateReach_thunk */
}

/* Puts the carry part in a state. 0 and 1 classify the object it reaches for (a curve, an anchor or neither), start the two reach animations at
   equal weights and queue Carry_UpdateReach_thunk; -1 lets the object go. */
extern "C" void Carry_SetState(CARRYPART *pcarry, int state)
{
    if (state == pcarry->state)
        return;
    if (pcarry->state == 1) {
        func_0012E460(&pcarry->act94);
        func_0012E460(&pcarry->act9C);
    }
    pcarry->state = state;
    pcarry->tState = g_2dded0.t;
    switch (state) {
    case 0:
    case 1:
        pcarry->field_0x90 = 1;
        pcarry->ploAnchor = pcarry->plo;
        if (FIsBasicDerivedFrom(pcarry->plo, 0xA)) {
            CRV *pcrv = (CRV *)pcarry->plo;
            FindCrvClosestPointAll(pcrv, PosLoWorld(pcarry->pjt), 0, 0, 0, 0, &pcarry->sPath);
            pcarry->field_0x90 = 0;
        } else if (FIsBasicDerivedFrom(pcarry->plo, 0x14) && (((CARRYANCHOR *)pcarry->plo)->grfPlayers & pcarry->pjt->field_0x1000)) {
            pcarry->field_0x90 = 2;
        } else if (FIsBasicDerivedFrom(pcarry->plo, 0x30)) {
            LO *ploAnchor = func_001CCA40(pcarry->pjt, pcarry->plo);
            if (ploAnchor) {
                pcarry->ploAnchor = ploAnchor;
                pcarry->field_0x90 = 2;
            }
        }
        if (pcarry->field_0x90 == 2)
            pcarry->actLook = func_0012DC18(pcarry->pjt, pcarry->pxfSource, 5, 7, 3, GetXfDofValue(pcarry->pxfSource, &pcarry->pxfSource->mat));
        pcarry->ablend[1].g = pcarry->ablend[0].g = 0.5f;
        ReblendAsegbl(pcarry->pasegbl);
        QueueSwCallbackOnce(&B_003DD490, pcarry->pjt, PMF_ARG(g_2a77c8, g_2a77c8.v), pcarry);
        break;
    case -1:
        func_0012E460(&pcarry->actLook);
        pcarry->field_0x90 = -1;
        pcarry->plo = 0;
        pcarry->sPath = 0.0f;
        pcarry->ploAnchor = 0;
        break;
    }
}
