// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "asega.h"
#include "diranim.h"



extern char D_002DA9D0[];
extern "C" void ApplyAsegToHandle(float, float, ASEG *, ALO *, int, ASEGA **);
extern "C" void SubscribeLoObject(BASIC *plo, BASIC *ploTarget);

extern "C" void StartDirAnim(DIRANIMS *pdiranims, ALO *palo, int grfapl, DIRANIM *pdiranim)
{
    memset(pdiranim, 0, 0x40);
    memset(pdiranim, 0, 0x40);
    pdiranim->pdiranims = pdiranims;
    pdiranim->palo = palo;
    pdiranim->pvtable = D_002DA9D0;
    pdiranim->grfapl = grfapl;
    pdiranim->field_0x0 = 0;
    pdiranim->field_0x4 = 0;
    ApplyAsegToHandle(0.0f, 1.0f, pdiranims->achoice[1].paseg, palo, grfapl, &pdiranim->pasega);
    SubscribeLoObject(pdiranim->pasega, (BASIC *)pdiranim);
    pdiranim->pchoice = &pdiranims->achoice[1];
}
