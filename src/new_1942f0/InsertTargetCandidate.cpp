// SPDX-License-Identifier: GPL-3.0-or-later
#include "ps2inline.h"
#include "vu0inline.h"
#include "sw.h"
#include "sly.h"
#include "moveab.h"
#include "targetlist.h"
#include "clock.h"

extern f32 RO_002BF664;
extern s32 B_002E1E4C;
extern SLY *g_2e1e40;

extern "C" {
void CopyAb__FPvT0Ui(void *destination, void *source, unsigned int byteCount);
struct LO;
s128 PosLoWorld(LO *plo);
}

static inline int FFartherThan(QW pos, QW posOther, float radius)
{
    return radius * radius < LaneX(SquaredLength(VectorSub(pos, posOther)));
}

/* Offers a target to the player's candidate list atgt, ordered by priority (iRank) and then by distance (sRank): filters it, works out
   its rank and point, drops a farther candidate of the same group, and inserts it if it beats one of the ctgt entries. */
extern "C" void InsertTargetCandidate(void *pv, JT *pjt, QW posFrom, LO *plo, TARGET *ptarget, int ctgt, TGT *atgt)
{
    if (plo->psoParent && FFartherThan(PosLoWorld(plo), posFrom, plo->radius))
        return;
    if (plo == (LO *)pjt->field_0x4D4 || plo == (LO *)pjt->pasegaJmp)
        return;
    if (ptarget->group && pjt->imemberAttach && ptarget->group == ((TARGET *)pjt->imemberAttach)->group)
        return;
    if (plo == pjt->field_0x37C || plo == pjt->field_0xF5C)
        return;
    if (pjt == g_2e1e40 && (plo == ((SLY *)pjt)->ploJtcs || plo == ((SLY *)pjt)->field_0x1F18))
        return;
    if (!(pjt->field_0x1000 & ptarget->grfTarget))
        return;
    if (B_002E1E4C) {
        if (pjt->field_0x4D4 || pjt->field_0xF5C)
            return;
        if (pjt == g_2e1e40 && (((SLY *)pjt)->ploJtcs || ((SLY *)pjt)->field_0x1F18))
            return;
    }
    TGT tgt;
    ptarget->GetParam(pjt, &tgt.s);
    ptarget->GetIndicatorPos(pjt, &tgt.pos, 0, tgt.s);
    tgt.sRank = LaneX(SqrtX(SquaredLength(VectorSub(posFrom, tgt.pos))));
    tgt.iRank = ptarget->priority;
    ptarget->AdjustDistance(&tgt.sRank);
    if (RO_002BF664 < tgt.sRank)
        return;
    int itgt;
    if (ptarget->group) {
        TGT *ptgt;
        for (itgt = 0; itgt < ctgt && (ptgt = &atgt[itgt])->ptgtdef; itgt++) {
            if (ptgt->ptgtdef->group == ptarget->group) {
                if (tgt.sRank < atgt[itgt].sRank) {
                    CopyAb__FPvT0Ui(&atgt[itgt], &atgt[itgt + 1], (ctgt - itgt - 1) * sizeof(TGT));
                    atgt[ctgt - 1].Clear();
                    atgt[ctgt - 1].sRank = RO_002BF664;
                    break;
                }
                return;
            }
        }
    }
    itgt = ctgt;
    do {
        itgt--;
        if (tgt.iRank < atgt[itgt].iRank || (atgt[itgt].iRank == tgt.iRank && atgt[itgt].sRank < tgt.sRank)) {
            itgt++;
            break;
        }
    } while (itgt != 0);
    if (itgt == ctgt)
        return;
    MoveAb(&atgt[itgt + 1], &atgt[itgt], (ctgt - itgt - 1) * sizeof(TGT));
    tgt.oid = (s32)plo;
    tgt.ptgtdef = ptarget;
    tgt.tShown = g_2dded0.t;
    tgt.ploClone = 0;
    tgt.dsdt = 0;
    atgt[itgt] = tgt;
}
