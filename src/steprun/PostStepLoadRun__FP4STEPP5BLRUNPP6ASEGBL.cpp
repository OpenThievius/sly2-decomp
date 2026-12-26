// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "alo.h"
#include "asega.h"
#include "runblend.h"
#include "xf.h"
#include "vu0inline.h"

extern "C" {
void FillBlAmrsg__FiiPviiP3OID(int, int, void *, int, int, const void *);
ASEGCHN *PchnFindAseg(ASEG *, ALO *, int, int);
void EnsureAsegBlendDynamic(ALO *, int, int, void *, int, const void *, const void *, ASEGBL **);
void BindAsegChn(ASEG *, ALO *, ASEGCHN *, SO **, XF **);
void ReblendAsegbl(ASEGBL *);
extern char D_002C3DC0[], D_002C3DC8[], D_002C3DD0[], D_002C3DD8[];
}

void PostStepLoadRun__FP4STEPP5BLRUNPP6ASEGBL(RUNBLEND *prun)
{
    if (prun->abl[0].paseg == 0)
        return;
    FillBlAmrsg__FiiPviiP3OID(sizeof(BLRUN), 2, prun->abl, 0x20, 2, D_002C3DC0);
    FillBlAmrsg__FiiPviiP3OID(sizeof(BLRUN), 2, prun->abl, 0x30, 2, D_002C3DC8);
    for (u32 ibl = 0; ibl < 2; ibl++) {
        BLRUN *pbl = &prun->abl[ibl];
        ASEG *paseg = pbl->paseg;
        if (paseg != 0) {
            VECTOR start, end;
            ASEGCHN *pchn = PchnFindAseg(paseg, prun->palo, 1, 1);
            pchn->panim->GetValues(0.0f, 1.0f, &start.x, 0);
            pchn->panim->GetValues(paseg->tLength, 1.0f, &end.x, 0);
            VectorHolder length = VectorHolderFromMemory(paseg->tLength); // retail: lw rX,off(rX); qmtc2.ni rX
            pbl->velocity = ScaleByReciprocalX(VectorSub(*(QW *)&end, *(QW *)&start), length.m_q);
        }
    }
    EnsureAsegBlendDynamic(prun->palo, sizeof(BLRUN), 2, prun->abl, 2, D_002C3DD8, D_002C3DD0, &prun->pasegbl);
    for (int ichn = 0; ichn < prun->pasegbl->cchn; ichn++) {
        ASEGCHN *pchn = &prun->pasegbl->achn[ichn];
        BLENDANIM *panimA;
        BLENDANIM *panimB;
        if ((int)pchn->grf < 0) {
            panimA = 0;
            panimB = (BLENDANIM *)pchn->panim;
        } else {
            panimA = (BLENDANIM *)pchn->panim;
            panimB = 0;
        }
        SO *pso;
        XF *pxf;
        BindAsegChn(prun->pasegbl, prun->palo, pchn, &pso, &pxf);
        switch (pxf->id) {
        case 16:
        case 18:
        case 20:
            if (panimA != 0)
                panimA->pmrsgc = &prun->pasegbl->pamrsgc[1];
            if (panimB != 0)
                panimB->pmrsgc = &prun->pasegbl->pamrsgc[1];
            break;
        case 17:
        case 19:
        case 21:
            break;
        default:
            if (panimA != 0)
                panimA->pmrsgc = 0;
            if (panimB != 0)
                panimB->pmrsgc = 0;
            break;
        }
    }
    ReblendAsegbl(prun->pasegbl);
}
