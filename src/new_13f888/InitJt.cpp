/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "jt.h"
extern "C" {
void InitStep(STEP *pstep);
struct JMP;
void InitJmp(JMP *pjmp, JT *pjt);
struct ATTACH;
struct SLY;
void InitAttach(ATTACH *pattach, SLY *pjt);
void func_0019F3E8(void *, void *);
struct JTZAP;
void InitJtZap(JTZAP *self, JT *pjt);
void bevy_player_p15_binoc_default(BINOC *self, JT *pjt);
struct CARRYTHROW;
void CarryThrow_Init(CARRYTHROW *pcarry, JT *pjtOwner);
struct JtPipe;
void InitJtPipe(void *, void *);
void func_00144638(void *, void *);
struct SO;
void SetAloInteract(SO *alo, unsigned mask, unsigned value);
}
extern "C" void InitJt(JT *pjt)
{
    InitStep(pjt);
    InitJmp((JMP *)pjt->PvJmp(), pjt);
    InitAttach((ATTACH *)pjt->PvAttach(), (SLY *)pjt);
    func_0019F3E8(pjt->PvPart9E0(), pjt);
    InitJtZap((JTZAP *)pjt->PvZap(), pjt);
    bevy_player_p15_binoc_default((BINOC *)pjt->PvBinoc(), pjt);
    CarryThrow_Init((CARRYTHROW *)pjt->PvCarry(), pjt);
    InitJtPipe(pjt->PvPipe(), pjt);
    func_00144638(pjt->PvVjoy(), pjt);
    pjt->field_0x103C = 20.0f;
    pjt->field_0x1048 = 125.0f;
    pjt->field_0x10F0 = 1;
    pjt->uFadeScale = pjt->uFadeScaleOther = 1.0f;
    pjt->dtGlanceMin = 1.5f;
    pjt->dtGlanceMax = 2.5f;
    pjt->dtGlanceWaitMin = 3.0f;
    pjt->dtGlanceWaitMax = 5.0f;
    pjt->fGadgetsAllowed = 1;
    pjt->field_0x1020 = 100.0f;
    pjt->nPowerMax = 100;
    pjt->tPowerUse = -60.0f;
    pjt->focusMode = -1;
    pjt->focusKind = -1;
    pjt->sidDefault = -1;
    pjt->field_0x10C8 = -1;
    SetAloInteract(pjt, 0x3FFFFFF, 0);
    SetAloInteract(pjt, 0x10FF00, 8);
}
