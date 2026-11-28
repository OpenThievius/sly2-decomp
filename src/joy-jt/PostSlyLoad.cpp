// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly.h"
/* the word at 0x58 of the part apartHide[0] points at: PostSlyLoad builds plookatBit5 on it (one reader; no PART header) */
struct PARTXFVIEW {
    u8 unknown_0x0[0x58];
    /* 0x58 */ struct XF *pxf;
};
extern "C" {
void BuildPlainBlend(SLY *, u8 *, void **);
struct ACTADJ *CreateXfActadj(SO *, XF *, s32);
void EnsureAsegBlendDynamic(SLY *, s32, s32, void *, s32, s32, s32, void *);
void InitJtLookRig(SLY *, s32);
void PostJtLoad();
void PostJtLoadSwing(SLY *, f32 *, ASEGBL **);
void PostStepLoadRun__FP4STEPP5BLRUNPP6ASEGBL(void *);
SMA *PsmaApplySm(SM *, ALO *, s32, s32);
void RemoveXfAct(SLY *, XF *, void *);
void SetJtState(SLY *, s32, s32);
void SetSoProperties(SLY *, s32, s32 *);
void *func_0012DC18(SLY *, XF *, s32, s32, s32, QW);
void func_0018B348(SLY *);
void func_001A6CA8(SLY *, s32);
void func_001CC5E8(u8 *, SLY *, ASEGA **);
XF *func_001F4C58(SLY *, s32, s32);
extern s32 D_002BF1B0;
extern QW g_2a2dd0;
void PostSlyLoad(SLY *psly) {
    void *pact;
    PostJtLoad();
    SetSoProperties(psly, 0x12, &D_002BF1B0);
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
    PostStepLoadRun__FP4STEPP5BLRUNPP6ASEGBL(psly->PvPart1320());
    PostStepLoadRun__FP4STEPP5BLRUNPP6ASEGBL(psly->PvPart1C30());
    BuildPlainBlend(psly, psly->blendB, &psly->field_0x1BC0);
    PostJtLoadSwing(psly, psly->awSwing, &psly->pasegblSwing);
    BuildPlainBlend(psly, psly->blendC, &psly->field_0x1F10);
    psly->alookat[0] = CreateXfActadj(psly, (XF *)psly->field_0x10B8, 5);
    psly->alookat[1] = CreateXfActadj(psly, psly->field_0x19C8, 5);
    psly->alookat[2] = CreateXfActadj(psly, psly->field_0x19C4, 5);
    psly->alookat[3] = CreateXfActadj(psly, psly->field_0x19D8, 7);
    psly->alookat[4] = CreateXfActadj(psly, psly->field_0x19D4, 7);
    psly->plookatBit5 = CreateXfActadj((SO *)psly->apartHide[0], ((PARTXFVIEW *)psly->apartHide[0])->pxf, 5);
    psly->plookatBit6 = CreateXfActadj(psly, psly->pxfCane, 5);
    pact = func_0012DC18(psly, psly->pxfCane, 5, 5, 2, g_2a2dd0);
    psly->field_0x1A00 = pact;
    RemoveXfAct(psly, psly->pxfCane, pact);
    InitJtLookRig(psly, 0x17);
    func_0018B348(psly);
    EnsureAsegBlendDynamic(psly, 0xC, 2, &psly->asweep[0].bl, 0, 0, 0, &psly->asweep[0].pasegbl);
    EnsureAsegBlendDynamic(psly, 0xC, 2, &psly->asweep[1].bl, 0, 0, 0, &psly->asweep[1].pasegbl);
    EnsureAsegBlendDynamic(psly, 0xC, 2, &psly->asweep[2].bl, 0, 0, 0, &psly->asweep[2].pasegbl);
    EnsureAsegBlendDynamic(psly, 0xC, 2, &psly->asweep[3].bl, 0, 0, 0, &psly->asweep[3].pasegbl);
    BuildPlainBlend(psly, psly->blendA, &psly->field_0x14D0);
    EnsureAsegBlendDynamic(psly, 0xC, 4, psly->field_0x1F60, 0, 0, 0, &psly->field_0x1F90);
    EnsureAsegBlendDynamic(psly, 0xC, 3, &psly->field_0x2014, 0, 0, 0, &psly->field_0x2038);
    psly->field_0x1804 = psly->apartHide[1];
    func_001CC5E8(psly->carry, psly, &psly->pasegaJtcs);
    SetJtState(psly, 0, -1);
    func_001A6CA8(psly, 1);
    SM *psm = psly->field_0x1D24;
    if (psm != 0) {
        psly->field_0x1D28 = PsmaApplySm(psm, psly->field_0x1D20, -1, 1);
    }
}
}
