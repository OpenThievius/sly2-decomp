// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "stepguard.h"
#include "goals.h"
#include "goalstack.h"
struct STEP;
extern "C" void UpdateStep(STEP *pstep);
extern "C" void UpdateGuardModeTimeout(STEPGUARD *);
extern "C" void UpdateGuardSensor(STEPGUARD *);
struct ANIMREF;
extern "C" int FDoneAnimref(ANIMREF *ref);
struct AIMSTATE;
extern "C" void SetGuardAimState(STEPGUARD *pguard, AIMSTATE *paimstate, int lookFrom, QW vecLook);
extern "C" void UpdateGuardAimLook(STEPGUARD *);
extern "C" void UpdateFallCheck(FALLCHECK *);
extern "C" void UpdateGuardDamage(GUARDDAMAGE *);
extern "C" void UpdateGuardHeadingGoal(GUARDHEADING *);
extern "C" s32 FAsegaGone(ASEGA *asega);
extern "C" void ReleaseAsegaHandle(ASEGA **);
extern "C" QW g_2a2dd0;

extern "C" void UpdateGuard(STEPGUARD *pguard)
{
    UpdateStep(pguard);
    if (((pguard->grfo >> 60) & 1) == 0 || pguard->mode == 0xE)
        return;
    UpdateGuardModeTimeout(pguard);
    UpdateGuardSensor(pguard);
    if (pguard->paimstate != 0 && FDoneAnimref(pguard->paimstate->panimref))
        SetGuardAimState(pguard, 0, 0, g_2a2dd0);
    if (pguard->pact != 0)
        UpdateGuardAimLook(pguard);
    if (pguard->fActionDone != 0)
        StartGuardQueuedPrize(pguard);
    UpdateFallCheck(pguard->pfallcheck);
    UpdateGuardDamage(pguard->pdamage);
    GoalStack_Update(pguard->pgoalstack());
    UpdateGuardHeadingGoal(&pguard->heading);
    if (pguard->pasega != 0 && FAsegaGone(pguard->pasega))
        ReleaseAsegaHandle(&pguard->pasega);
    if (pguard->field_0x4A4 != 0 && pguard->psoSurface != 0)
        pguard->posCopy = *pguard->ppos;
}
