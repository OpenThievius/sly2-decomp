// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "asega.h"
#include "diranim.h"



extern char g_vtableDirAnim[];
extern "C" void ApplyAsegToHandle(ASEG *paseg, ALO *paloRoot, float tLocal, float svtLocal, int grfapl, ASEGA **ppasega);
extern "C" void SubscribeLoObject(BASIC *plo, BASIC *ploTarget);

extern "C" void StartDirAnim(DIRANIMS *pdiranims, ALO *palo, int grfapl, DIRANIM *pdiranim)
{
    memset(pdiranim, 0, 0x40);
    memset(pdiranim, 0, 0x40);
    pdiranim->pdiranims = pdiranims;
    pdiranim->palo = palo;
    pdiranim->pvtable = g_vtableDirAnim;
    pdiranim->grfapl = grfapl;
    pdiranim->field_0x0 = 0;
    pdiranim->field_0x4 = 0;
    ApplyAsegToHandle(pdiranims->achoice[1].paseg, palo, 0.0f, 1.0f, grfapl, &pdiranim->pasega);
    SubscribeLoObject(pdiranim->pasega, (BASIC *)pdiranim);
    pdiranim->pchoice = &pdiranims->achoice[1];
}
