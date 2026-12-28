// SPDX-License-Identifier: GPL-3.0-or-later
#include "asega.h"
#include "jtpipe.h"
/* JTPIPE under its own name, so PostJtLoadPipe keeps its symbol */
struct JTPIPEBLEND : JTPIPE {};

extern "C" {
struct SO;
ASEGCHN *PchnFindAseg(ASEG *paseg, SO *pso, int dof, int fStripOnly);
void EnsureAsegBlendDynamic(ALO *paloRoot, int cbBl, int cbl, void *abl, int cmrsgc, const int *aibMrsg, const int *acmrsg, ASEGBL **ppasegbl);
}
extern "C" void PostJtLoadPipe(JTPIPEBLEND *ppipe)
{
    float posStart[4];
    float posEnd[4];
    PIPEBLENDENTRY *pent = &ppipe->aent[0];
    for (int ientry = 0; ientry < 2; ientry++) {
        ASEG *paseg = pent->paseg;
        if (paseg != 0) {
            ASEGCHN *pchn = PchnFindAseg(paseg, ppipe->pjt, 1, 1);
            if (pchn != 0) {
                pchn->panim->GetValues(0.0f, 1.0f, posStart, 0);
                pchn->panim->GetValues(paseg->tLength, 1.0f, posEnd, 0);
                pent->speed = (posStart[2] - posEnd[2]) / paseg->tLength;
            }
        }
        pent++;
    }
    EnsureAsegBlendDynamic((ALO *)ppipe->pjt, sizeof(PIPEBLENDENTRY), 2, &ppipe->aent[0], 0, 0, 0, (ASEGBL **)&ppipe->pasegSlide);
}
