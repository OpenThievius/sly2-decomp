// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "stepguard.h"
#include "guard.h"
extern "C" const float RO_FLT_002A8600;
extern "C" const float RO_FLT_002A8604;
extern "C" int D_002C3CF0;
extern "C" void InitStep(STEP *);
extern "C" void EnsureGuardSharedLo(void);
struct LO;
struct SO;
extern "C" LO *PloNew(int cid, SO *paloParent, int oid, int isplice);
extern "C" void SetAloFreezeMode(LO *plo, int freezeMode);
extern "C" void ResetGuardAnimrefArrays(STEPGUARD *);
struct GUARDHEADING;
struct STEP;
extern "C" void SetGuardHeadingStep(struct GUARDHEADING *pheading, struct STEP *pstep);

extern "C" void InitGuard(STEPGUARD *pguard)
{
    InitStep(pguard);
    EnsureGuardSharedLo();
    pguard->psensor = (SENSOR *)PloNew(0x10, 0, 0x288, -1);
    SetAloFreezeMode(pguard->psensor, 2);
    SENSOR *psensor = pguard->psensor;
    s32 grf = psensor->grfSw;
    if (!(grf & 1))
        psensor->pgrfentry->grf = (s32)psensor->pgrfentry->grf & ~2;
    else
        psensor->grfSw = grf & ~2;
    pguard->lmDistance.gMin = 300.0f;
    pguard->lmDistance.gMax = 1200.0f;
    float radYaw = 0.78539824f;
    float radPitch = 1.308997f;
    pguard->lmYaw.gMin = -radYaw;
    pguard->lmYaw.gMax = radYaw;
    pguard->lmPitch.gMin = -radPitch;
    pguard->lmPitch.gMax = radPitch;
    pguard->gNear = 800.0f;
    pguard->gFar = 1200.0f;
    pguard->lmHorizontalDistance.gMin = 300.0f;
    pguard->lmHorizontalDistance.gMax = 450.0f;
    pguard->lm.gMin = 300.0f;
    pguard->lm.gMax = 600.0f;
    pguard->field_0x2CC.gMin = RO_FLT_002A8600;
    pguard->field_0x2CC.gMax = RO_FLT_002A8600;
    pguard->field_0x364 = 1;
    pguard->field_0x370.gMin = -100.0f;
    pguard->field_0x370.gMax = 350.0f;
    pguard->field_0x378 = 1000.0f;
    pguard->field_0x37C = 1;
    pguard->field_0x380.gMin = -800.0f;
    pguard->field_0x380.gMax = 800.0f;
    pguard->field_0x388 = 3000.0f;
    pguard->sensing = 1;
    pguard->field_0xE7C = 16.0f;
    pguard->field_0xE80 = 20.0f;
    pguard->field_0xE84 = 50;
    pguard->fActive = 1;
    pguard->field_0xE68 = -1;
    pguard->field_0xE6C = 5.5f;
    pguard->field_0xE70 = 6.5f;
    pguard->field_0xE78 = 0;
    pguard->grftakCommandA = 0x29FF7E;
    pguard->grftakCommand9 = 0x20F800;
    pguard->grftakCommandB = 0xF800;
    pguard->field_0x360 = -10.0f;
    pguard->field_0x4A0 = 1;
    pguard->field_0x260 = 1.5f;
    pguard->grfso = (pguard->grfso & ~0xF0000UL) | 0x20000;
    pguard->cprize = -1;
    pguard->modePath = -1;
    pguard->state = -1;
    pguard->dPrize = -200;
    pguard->mode = -1;
    pguard->animSaved[1] = RO_FLT_002A8604;
    pguard->field_0x1000 = D_002C3CF0;
    ResetGuardAnimrefArrays(pguard);
    SetGuardHeadingStep(&pguard->heading, pguard);
}
