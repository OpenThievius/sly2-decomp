// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "alo.h"
#include "asega.h"
#include "runblend.h"
#include "xf.h"
#include "vu0inline.h"
#include "vectorquad.h"

extern "C" {
void FillBlAmrsg__FiiPviiP3OID(int, int, void *, int, int, const void *);
struct SO;
ASEGCHN *PchnFindAseg(ASEG *paseg, SO *pso, int dof, int fStripOnly);
void EnsureAsegBlendDynamic(ALO *paloRoot, int cbBl, int cbl, void *abl, int cmrsgc, const int *aibMrsg, const int *acmrsg, ASEGBL **ppasegbl);
void ReblendAsegbl(ASEGBL *);
extern char g_aoidBlrunA[], g_aoidBlrunB[], D_002C3DD0[], D_002C3DD8[];
}

/* Once the first run has its aseg, builds the blend of the two and sets the section that times each channel: the second for transform
   ids 16, 18 and 20, none for ids outside 16 to 21, which keep theirs. */
void PostStepLoadRun__FP4STEPP5BLRUNPP6ASEGBL(RUNBLEND *prun)
{
    if (prun->abl[0].paseg == 0)
        return;
    FillBlAmrsg__FiiPviiP3OID(sizeof(BLRUN), 2, prun->abl, 0x20, 2, g_aoidBlrunA);
    FillBlAmrsg__FiiPviiP3OID(sizeof(BLRUN), 2, prun->abl, 0x30, 2, g_aoidBlrunB);
    for (u32 ibl = 0; ibl < 2; ibl++) {
        BLRUN *pbl = &prun->abl[ibl];
        ASEG *paseg = pbl->paseg;
        if (paseg != 0) {
            VECTORQUAD start, end;
            ASEGCHN *pchn = PchnFindAseg(paseg, prun->palo, 1, 1);
            pchn->panim->GetValues(0.0f, 1.0f, &start.v.x, 0);
            pchn->panim->GetValues(paseg->tLength, 1.0f, &end.v.x, 0);
            VectorHolder length = VectorHolderFromMemory(paseg->tLength);
            pbl->velocity = ScaleByReciprocalX(VectorSub(end.q, start.q), length.m_q);
        }
    }
    EnsureAsegBlendDynamic(prun->palo, sizeof(BLRUN), 2, prun->abl, 2, (int *)D_002C3DD8, (int *)D_002C3DD0, &prun->pasegbl);
    for (int ichn = 0; ichn < prun->pasegbl->cchn; ichn++) {
        ASEGCHN *pchn = &prun->pasegbl->achn[ichn];
        BLENDANIM *panimMain;
        BLENDANIM *panimAlt;
        if (pchn->fAlt) {
            panimMain = 0;
            panimAlt = (BLENDANIM *)pchn->panim;
        } else {
            panimMain = (BLENDANIM *)pchn->panim;
            panimAlt = 0;
        }
        SO *pso;
        XF *pxf;
        BindAsegChn(prun->pasegbl, prun->palo, pchn, &pso, &pxf);
        switch (pxf->id) {
        case 16:
        case 18:
        case 20:
            if (panimMain != 0)
                panimMain->pmrsgc = &prun->pasegbl->pamrsgc[1];
            if (panimAlt != 0)
                panimAlt->pmrsgc = &prun->pasegbl->pamrsgc[1];
            break;
        case 17:
        case 19:
        case 21:
            break;
        default:
            if (panimMain != 0)
                panimMain->pmrsgc = 0;
            if (panimAlt != 0)
                panimAlt->pmrsgc = 0;
            break;
        }
    }
    ReblendAsegbl(prun->pasegbl);
}
