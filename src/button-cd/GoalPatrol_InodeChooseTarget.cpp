// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "crv.h"
#include "ps2inline.h"
#include "lm.h"
#include "goalpatrol.h"
#include "cm.h"
#include "sw.h"

struct CONSTR;
extern "C" {
PO *PpoSwFocusBase(SW *);
struct LO;
s128 PosLoWorld(LO *plo);
void FindCrvClosestPointAll(CRV *pcrv, QW pos, CONSTR *pconstr, QW *pposClosest, QW *pnormTangentClosest, float *pu, float *ps);
}
int FCheckLm(LM *, float);
extern "C" SW g_sw;
extern "C" CM g_cm;
extern "C" LM D_002BD480;
extern "C" LM D_002BD488;
extern "C" LM D_002BD490;
extern "C" LM D_002BD498;
extern "C" LM D_002BD4A0;
static inline float GFracLm(LM *plm, float g)
{
    if (plm->gMin == plm->gMax)
        return 0.0f;
    return (g - plm->gMin) / (plm->gMax - plm->gMin);
}
extern "C" int GoalPatrol_InodeChooseTarget(GOALPATROL *pgoal)
{
    VECTOR posScreen;
    float sPlayer;
    int iBest = -1;
    float gBest = -1.0f;
    PO *ppo = PpoSwFocusBase(&g_sw);
    PATH *ppath = pgoal->ppath;
    FindCrvClosestPointAll(ppath->pcrv, PosLoWorld(ppo), 0, 0, 0, 0, &sPlayer);
    for (int i = 0; i < pgoal->ppath->cnode; i++) {
        PATHNODE *pnode = &pgoal->ppath->anode[i];
        if (pnode->plo == 0)
            continue;
        float ds = sPlayer - pgoal->ppath->pcrv->as[i];
        if (pgoal->ppath->field_0x50 == 1)
            ds = -ds;
        float gDist;
        if (FCheckLm(&D_002BD480, ds))
            gDist = GFracLm(&D_002BD480, ds);
        else if (FCheckLm(&D_002BD488, ds))
            gDist = 1.0f - GFracLm(&D_002BD488, ds);
        else
            gDist = 0.0f;
        *(QW *)&posScreen = ConvertCmWorldToScreen(&g_cm, pgoal->ppath->pcrv->apos[i]);
        float gDepth;
        if (FCheckLm(&D_002BD490, posScreen.z))
            gDepth = GFracLm(&D_002BD490, posScreen.z);
        else if (FCheckLm(&D_002BD498, posScreen.z))
            gDepth = 1.0f - GFracLm(&D_002BD498, posScreen.z);
        else
            gDepth = 0.0f;
        float gCenter;
        float sCenter = Sqrt(posScreen.x * posScreen.x + posScreen.y * posScreen.y);
        if (FCheckLm(&D_002BD4A0, sCenter))
            gCenter = 1.0f - GFracLm(&D_002BD4A0, sCenter);
        else
            gCenter = 0.0f;
        float g = gDist * 0.5f + gDepth * 0.15f + gCenter * 0.35f;
        if (gBest < g) {
            gBest = g;
            iBest = i;
        }
    }
    return iBest;
}
