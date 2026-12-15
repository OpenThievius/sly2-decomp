// SPDX-License-Identifier: GPL-3.0-or-later
#include "clock.h"
#include "jt.h"
#include "ps2inline.h"
#include "sly.h"
#include "sw.h"
#include "vu0inline.h"

extern "C" {
QW PosLoWorld(LO *plo);
void CopyAb__FPvT0Ui(void *pdst, void *psrc, unsigned int cb);
void *memmove(void *pdst, const void *psrc, unsigned int cb);
void *memset(void *pdst, int value, unsigned int cb);
extern SLY *g_2e1e40;
extern int B_002E1E4C;
extern f32 RO_002BF664;
}

void InsertTargetCandidate(void *, JT *pjt, QW posFrom, LO *plo, TGTDEF *ptgtdef, int ctgt, TGT *atgt)
{
    int index = ctgt;
    if (plo->psoParent != 0) {
        QW pos = PosLoWorld(plo);
        f32 radius = plo->radius;
        f32 radiusSquared = radius * radius;
        f32 distanceSquared = LaneX(SquaredLength(VectorSub(pos, posFrom)));
        int fOutOfRange = radiusSquared < distanceSquared;
        if (fOutOfRange)
            return;
    }

    if ((void *)pjt->field_0x4D4 == (void *)plo || (void *)pjt->pasegaJmp == (void *)plo)
        return;
    TGTDEF *pactiveTarget = (TGTDEF *)pjt->imemberAttach;
    if (ptgtdef->group != 0 && pactiveTarget != 0 && pactiveTarget->group == ptgtdef->group)
        return;
    if (pjt->field_0x37C == plo || pjt->field_0xF5C == plo)
        return;

    if (pjt == g_2e1e40 && (((SLY *)pjt)->ploJtcs == plo || ((SLY *)pjt)->field_0x1F18 == plo))
        return;
    if ((pjt->field_0x1000 & ptgtdef->grfTarget) == 0)
        return;
    if (B_002E1E4C != 0) {
        if (pjt->field_0x4D4 != 0 || pjt->field_0xF5C != 0)
            return;
        if (pjt == g_2e1e40 && (((SLY *)pjt)->ploJtcs != 0 || ((SLY *)pjt)->field_0x1F18 != 0))
            return;
    }

    TGT candidate;
    ptgtdef->GetParam(pjt, &candidate.s);
    ptgtdef->GetIndicatorPos(pjt, &candidate.pos, 0, candidate.s);
    QW difference = VectorSub(posFrom, candidate.pos);
    candidate.iRank = ptgtdef->priority;
    candidate.sRank = LaneX(SqrtX(SquaredLength(difference)));
    ptgtdef->AdjustDistance(&candidate.sRank);
    if (RO_002BF664 < candidate.sRank)
        return;

    int group = ptgtdef->group;
    if (group != 0 && ctgt > 0 && atgt[0].ptgtdef != 0) {
        index = 0;
        do {
            TGT *entry = &atgt[index];
            if (entry->ptgtdef->group == group) {
                if (candidate.sRank < entry->sRank) {
                    CopyAb__FPvT0Ui(entry, entry + 1, (ctgt - index - 1) * sizeof(TGT));
                    memset(&atgt[ctgt - 1], 0, sizeof(TGT));
                    atgt[ctgt - 1].sRank = RO_002BF664;
                    break;
                }
                return;
            }
            index++;
        } while (index < ctgt && atgt[index].ptgtdef != 0);
        index = ctgt;
    }

    int priority = candidate.iRank;
    f32 distance = candidate.sRank;
    TGT *previous = &atgt[index - 1];
    for (;;) {
        int previousPriority = previous->iRank;
        index--;
        if (priority < previousPriority) {
            index++;
            break;
        }
        if (previousPriority == priority && previous->sRank < distance) {
            index++;
            break;
        }
        if (index == 0)
            break;
        previous--;
    }
    if (index == ctgt)
        return;

    memmove(&atgt[index + 1], &atgt[index], (ctgt - index) * sizeof(TGT));
    candidate.oid = (sptr)plo;
    candidate.ptgtdef = ptgtdef;
    candidate.ploClone = 0;
    candidate.tShown = g_2dded0.t;
    candidate.dsdt = 0.0f;
    atgt[index] = candidate;
}
