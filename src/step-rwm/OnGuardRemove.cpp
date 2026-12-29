// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
extern "C" const float RO_002A8610;
extern "C" int D_002C3CF0;
void *memset(void *, int, unsigned int);
extern "C" void SO_OnPoolRelease(SO *so, void *pool);
extern "C" void ClearGuardPathMode(STEPGUARD *);
extern "C" void ClearGuardSensing(STEPGUARD *);
extern "C" void SetGuardMode(STEPGUARD *, int);
extern "C" void SetGuardAlertObject(STEPGUARD *pguard, struct BASIC *pbasicAlert);

extern "C" void OnGuardRemove(STEPGUARD *guard, void *pool)
{
    SO_OnPoolRelease(guard, pool);
    ClearGuardPathMode(guard);
    guard->field_0x2E8 = 0;
    memset(guard->scratch, 0, 0xC);
    guard->field_0xE94 = 0;
    guard->psensor->fForce = 0;
    guard->psensor->fSuppress = 0;
    guard->cguardact = 0;
    guard->iguardactCur = 0;
    guard->fActionDone = 0;
    guard->fEnabled = 0;
    guard->cploCandidate = 0;
    guard->cploBlocker = 0;
    guard->field_0x390 = 0;
    SetGuardAlertObject(guard, 0);
    ClearGuardSensing(guard);
    guard->field_0x330 = 0;
    guard->ptargetGoto = 0;
    guard->field_0xFC8 = 0;
    guard->field_0xFCC = 0;
    guard->field_0x360 = -10.0f;
    guard->field_0x4A0 = 1;
    guard->animSaved[1] = RO_002A8610;
    guard->field_0x1000 = D_002C3CF0;
    SetGuardPrizeState(guard, -1);
    SetGuardMode(guard, -1);
}
