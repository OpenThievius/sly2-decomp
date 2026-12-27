/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "jt.h"
extern "C" {
void InitStep(STEP *pstep);
void InitJmp(void *, void *);
void InitAttach(void *, void *);
void func_0019F3E8(void *, void *);
void InitJtZap(void *, void *);
void bevy_player_p15_binoc_default(void *, void *);
void CarryThrow_Init(void *, void *);
void InitJtPipe(void *, void *);
void func_00144638(void *, void *);
struct SO;
void SetAloInteract(SO *alo, unsigned mask, unsigned value);
}
void InitJt(JT *pjt)
{
    InitStep(pjt);
    InitJmp(pjt->PvJmp(), pjt);
    InitAttach(pjt->PvAttach(), pjt);
    func_0019F3E8(pjt->PvPart9E0(), pjt);
    InitJtZap(pjt->PvZap(), pjt);
    bevy_player_p15_binoc_default(pjt->PvBinoc(), pjt);
    CarryThrow_Init(pjt->PvCarry(), pjt);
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
