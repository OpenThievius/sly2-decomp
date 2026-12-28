// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
#include "goals.h"
extern "C" {
struct SO;
void SO_OnPoolClaim(SO *so, void *pool);
void GoalStack_Clear(GOALSTACK *);
void InitGuardHeading(GUARDHEADING *);
void SetGuardGrfsgs(STEPGUARD *, u64);
void ResetFallCheck(FALLCHECK *);
void ResetGuardDamage(GUARDDAMAGE *);
void EnableFallCheck(FALLCHECK *);
struct LO;
s128 PosLoWorld(LO *plo);
float RadYawSo(SO *pso);
struct STEP;
void SetStepRadTarget(STEP *pstep, float rad);
u64 GrfsgsFromSgs(int sgs);
struct GUARDANIM;
GUARDANIM *PguardanimBestMatch(STEPGUARD *pguard, u64 grf);
struct SENSOR;
struct LO;
void AddSensorLoExcept(SENSOR *sensor, void *excluded, LO *object);
void RefillGuardPrizeQueue(STEPGUARD *);
GOAL *PushStepGoal(STEP *, int);
struct LO;
void AttachLo(LO *plo, LO *ploParent, int grf);
extern LO *g_2e1e40, *g_2f7900, *g_2dd5bc;
extern STEPGUARD *B_002DD648;
}
extern "C" void OnGuardAdd(STEPGUARD *pguard, void *ppool)
{
    SO_OnPoolClaim(pguard, ppool);
    void *pposHome = &pguard->posHome;
    pguard->field_0x33C = pguard->field_0x338;
    pguard->field_0xE88 = pguard->field_0xE84;
    pguard->field_0x344 = pguard->field_0x340;
    GoalStack_Clear(pguard->pgoalstack());
    InitGuardHeading(&pguard->heading);
    SetGuardGrfsgs(pguard, 0);
    ResetFallCheck(pguard->pfallcheck);
    ResetGuardDamage(pguard->pdamage);
    EnableFallCheck(pguard->pfallcheck);
    pguard->posHome = PosLoWorld(pguard);
    pguard->radHome = RadYawSo(pguard);
    pguard->phome->pposHome = pposHome;
    pguard->phome->yaw = pguard->radHome;
    SetStepRadTarget(pguard, pguard->radHome);
    pguard->grf = 0;
    if (PguardanimBestMatch(pguard, GrfsgsFromSgs(9)))
        pguard->grf |= 2;
    else
        pguard->field_0xE78 = 2;
    if (PguardanimBestMatch(pguard, GrfsgsFromSgs(8)))
        pguard->grf |= 4;
    if (PguardanimBestMatch(pguard, GrfsgsFromSgs(0xF)))
        pguard->grf |= 1;
    if (PguardanimBestMatch(pguard, GrfsgsFromSgs(0x11)))
        pguard->grf |= 8;
    AddSensorLoExcept(pguard->psensor, pguard, g_2e1e40);
    AddSensorLoExcept(pguard->psensor, pguard, g_2f7900);
    AddSensorLoExcept(pguard->psensor, pguard, g_2dd5bc);
    AddSensorLoExcept(pguard->psensor, pguard, (LO *)B_002DD648);
    if (pguard->prig) {
        RefillGuardPrizeQueue(pguard);
        StartGuardQueuedPrize(pguard);
    }
    if (pguard->field_0xFEC)
        pguard->field_0xFEC->Remove();
    PushStepGoal(pguard, GOALCID_Brain)->Activate();
    AttachLo(pguard->psensor, pguard, 0xF);
    pguard->psensor->powner = pguard;
    pguard->psensor->poxa = pguard->poxa;
}
