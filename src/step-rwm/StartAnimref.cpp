// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "guard.h"
#include "stepguard.h"
struct DIRANIM;
struct DIRANIMS;
extern "C" {
void ApplyAseg(void *paseg, void *paloRoot, float tLocal, float svtLocal, int grfapl, void **ppinst);
void PsmaApplySmInternal_thunk(void *psma, void *paloRoot, int tLocal, int grfapl, void **ppinst);
struct STEP;
void StartJumpAnim(struct JUMPANIM *pjumpanim, struct STEP *pso, s32 field_0x3C, struct JUMPER *pjumper);
void StartDirAnim(DIRANIMS *pdiranims, ALO *palo, int grfapl, DIRANIM *pdiranim);
}

extern "C" void StartAnimref(float gStart, ANIMREF *ref, STEPGUARD *owner, int grf)
{
    switch (ref->kind) {
    case 0:
        ApplyAseg(ref->pdata, owner, gStart, 1.0f, grf, &ref->pinst);
        ((BASIC *)ref->pinst)->OnAdd();
        break;
    case 1:
        PsmaApplySmInternal_thunk(ref->pdata, owner, -1, grf, &ref->pinst);
        ((BASIC *)ref->pinst)->OnAdd();
        break;
    case 2:
        ref->pinst = &owner->jumper;
        StartJumpAnim((JUMPANIM *)ref->pdata, owner, grf, &owner->jumper);
        ((BASIC *)ref->pinst)->OnAdd();
        break;
    case 3:
        ref->pinst = owner->diranim;
        StartDirAnim((DIRANIMS *)ref->pdata, (ALO *)owner, grf, (DIRANIM *)owner->diranim);
        ((BASIC *)ref->pinst)->OnAdd();
        break;
    case -1:
        return;
    }
}
