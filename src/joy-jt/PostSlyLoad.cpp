// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly.h"
extern "C" {
struct ENT;
void BuildPlainBlend(void *palo, ENT *aent, int *ppasegbl);
struct ACT;
ACT *CreateXfActadj(ALO *palo, XF *pxf, s32 priority);
void EnsureAsegBlendDynamic(ALO *paloRoot, int cbBl, int cbl, void *abl, int cmrsgc, const int *aibMrsg, const int *acmrsg, ASEGBL **ppasegbl);
struct JT;
void InitJtLookRig(JT *self, int oid);
void PostJtLoad(JT *self);
void PostJtLoadSwing(ALO *palo, float *agSwing, ASEGBL **ppasegbl);
struct RUNBLEND;
void PostStepLoadRun__FP4STEPP5BLRUNPP6ASEGBL(RUNBLEND *prun);
SMA *PsmaApplySm(SM *, ALO *, s32, s32);
void RemoveXfAct(ALO *palo, XF *pxf, ACT *pact);
void SetJtState(SLY *, s32, s32);
#include "soproperty.h"
void SetSoProperties(SO *pso, int cproperty, const SOPROPERTY *aproperty);
struct ACT1;
ACT1 *func_0012DC18(ALO *palo, XF *pxf, int priority, int xfk, int mode, QW posTarget);
void func_0018B348(SLY *);
struct LOFREEZE;
void func_001A6CA8(LOFREEZE *plo, int freezeMode);
struct CARRYPART;
void func_001CC5E8(CARRYPART *pcarry, JT *pjt, void *ppasega);
struct XF;
struct SO;
XF *func_001F4C58(SO *pso, int oid, int dof);
extern s32 D_002BF1B0;
extern QW g_2a2dd0;
void PostSlyLoad(SLY *psly) {
    PostJtLoad((JT *)psly);
    SetSoProperties(psly, 0x12, (const SOPROPERTY *)&D_002BF1B0);
    psly->field_0x10B8 = func_001F4C58(psly, 0x138, 1);
    psly->field_0x19E0 = func_001F4C58(psly, 0x18, 6);
    psly->field_0x19DC = func_001F4C58(psly, 0x19, 6);
    psly->field_0x19D8 = func_001F4C58(psly, 0x13, 1);
    psly->field_0x19D4 = func_001F4C58(psly, 0x12, 1);
    psly->field_0x19D0 = func_001F4C58(psly, 0x1C, 6);
    psly->field_0x19CC = func_001F4C58(psly, 0x1D, 6);
    psly->field_0x19C8 = func_001F4C58(psly, 0xD, 1);
    psly->field_0x19C4 = func_001F4C58(psly, 0xC, 1);
    psly->pxfCane = func_001F4C58(psly, 0xC, 6);
    PostStepLoadRun__FP4STEPP5BLRUNPP6ASEGBL((RUNBLEND *)psly->PvPart1320());
    PostStepLoadRun__FP4STEPP5BLRUNPP6ASEGBL((RUNBLEND *)psly->PvPart1C30());
    BuildPlainBlend(psly, (ENT *)psly->blendB, (int *)&psly->field_0x1BC0);
    PostJtLoadSwing((ALO *)psly, psly->awSwing, &psly->pasegblSwing);
    BuildPlainBlend(psly, (ENT *)psly->blendC, (int *)&psly->field_0x1F10);
    psly->alookat[0] = (ACTADJ *)CreateXfActadj((ALO *)psly, (XF *)psly->field_0x10B8, 5);
    psly->alookat[1] = (ACTADJ *)CreateXfActadj((ALO *)psly, psly->field_0x19C8, 5);
    psly->alookat[2] = (ACTADJ *)CreateXfActadj((ALO *)psly, psly->field_0x19C4, 5);
    psly->alookat[3] = (ACTADJ *)CreateXfActadj((ALO *)psly, psly->field_0x19D8, 7);
    psly->alookat[4] = (ACTADJ *)CreateXfActadj((ALO *)psly, psly->field_0x19D4, 7);
    psly->plookatBit5 = (ACTADJ *)CreateXfActadj((ALO *)psly->apartHide[0], ((SO *)psly->apartHide[0])->pxfLinear, 5);
    psly->plookatBit6 = (ACTADJ *)CreateXfActadj((ALO *)psly, psly->pxfCane, 5);
    ACT1 *pact = func_0012DC18((ALO *)psly, psly->pxfCane, 5, 5, 2, g_2a2dd0);
    psly->field_0x1A00 = pact;
    RemoveXfAct((ALO *)psly, psly->pxfCane, (ACT *)pact);
    InitJtLookRig(psly, 0x17);
    func_0018B348(psly);
    EnsureAsegBlendDynamic((ALO *)psly, 0xC, 2, &psly->asweep[0].bl, 0, 0, 0, &psly->asweep[0].pasegbl);
    EnsureAsegBlendDynamic((ALO *)psly, 0xC, 2, &psly->asweep[1].bl, 0, 0, 0, &psly->asweep[1].pasegbl);
    EnsureAsegBlendDynamic((ALO *)psly, 0xC, 2, &psly->asweep[2].bl, 0, 0, 0, &psly->asweep[2].pasegbl);
    EnsureAsegBlendDynamic((ALO *)psly, 0xC, 2, &psly->asweep[3].bl, 0, 0, 0, &psly->asweep[3].pasegbl);
    BuildPlainBlend(psly, (ENT *)psly->blendA, (int *)&psly->field_0x14D0);
    EnsureAsegBlendDynamic((ALO *)psly, 0xC, 4, psly->field_0x1F60, 0, 0, 0, &psly->field_0x1F90);
    EnsureAsegBlendDynamic((ALO *)psly, 0xC, 3, &psly->field_0x2014, 0, 0, 0, (ASEGBL **)&psly->field_0x2038);
    psly->field_0x1804 = psly->apartHide[1];
    func_001CC5E8((CARRYPART *)psly->carry, psly, &psly->pasegaJtcs);
    SetJtState(psly, 0, -1);
    func_001A6CA8((LOFREEZE *)psly, 1);
    SM *psm = psly->field_0x1D24;
    if (psm != 0) {
        psly->field_0x1D28 = PsmaApplySm(psm, psly->field_0x1D20, -1, 1);
    }
}
}
