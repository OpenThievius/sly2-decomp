// SPDX-License-Identifier: GPL-3.0-or-later
#include "bentley.h"
#include "clock.h"
#include "joy.h"
extern "C" {
struct CARRYTHROW;
void CarryThrow_Update(CARRYTHROW *pcarry);
void ClearVjoyPresses(JOY *, int);
s32 FAsegaGone(ASEGA *asega);
struct ATTACH;
int FAttachGroundTarget(ATTACH *pattach, int arg1, int arg2);
s32 FButtonPressedWithin(struct JOY *pjoy, u32 grfbtn, f32 dt);
struct JT;
int FJtInFocusRange(JT *jt, int fWide);
struct SMA;
s32 FSmaRetracted(SMA *psma);
s32 GrfbtnVjoyPressedWithin(JOY *pjoy, u32 grfbtn, f32 dtWithin);
BENTLEYSLOT *PslotBentleyGadget(BENTLEY *, int);
void SetBentleyState(BENTLEY *, int);
struct JMP;
void SetJmpState(JMP *pjmp, int kind, int param, void *pvBody);
void StartBinoc(BINOC *binoc, int mode, void *so, void *blot);
void UpdateAttachInput(ATTACH *pattach);
void UpdateBentleyAim(BENTLEY *);
void UpdateBentleyGadget(BENTLEY *);
void UpdateJmpBodyState(JMP *pjmp);
struct JTPIPE;
void UpdateJtActivePipe(JTPIPE *ppipe);
struct JTZAP;
void UpdateZap(JTZAP *zap);
void func_001367D8(BENTLEY *);
extern float g_dtBentleyActiveDelay;
static inline void StartSelectedGadget(BENTLEY *self)
{
    ClearVjoyPresses(self->pjoy, 0x10);
    self->pslotActive = PslotBentleyGadget(self, self->field_0x1870);
    SetBentleyState(self, 6);
}

void UpdateBentleyActive(BENTLEY *self)
{
    unsigned stateOld;
    do {
        stateOld = self->state;
        switch (stateOld) {
        case 2: case 4: case 6: case 8: case 9: case 10: case 11: case 13: case 14:
            break;
        case 3:
            if (self->attachKind != 1 && self->attachKind != 0xC && g_2dded0.t - self->tJump > 0.1f)
                SetJmpState((JMP *)self->PvJmp(), 0, 0, 0);
            break;
        default:
            if (g_2dded0.t - self->tJump > 0.1f)
                SetJmpState((JMP *)self->PvJmp(), 0, 0, 0);
            break;
        }
        switch (self->state) {
        case 0: case 1: case 7:
            if (!(self->pjoy->grfbtn & JOYBTN_R1) && FJtInFocusRange(self, 0))
                SetBentleyState(self, 5);
            else if (FButtonPressedWithin(self->pjoy, 0x40, 0.1f))
                SetJmpState((JMP *)self->PvJmp(), 1, 0, 0);
            else if (GrfbtnVjoyPressedWithin(self->pjoy, 0x400, 0.15f) && self->FCanUseGadget(3)) {
                ClearVjoyPresses(self->pjoy, 0x400);
                StartBinoc((BINOC *)self->PvBinoc(), 0, 0, 0);
            } else if (GrfbtnVjoyPressedWithin(self->pjoy, 0x10, 0.15f) && self->FCanUseGadget(self->field_0x1870)) {
                StartSelectedGadget(self);
            } else if (FButtonPressedWithin(self->pjoy, 0x20, 0.2f))
                FAttachGroundTarget((ATTACH *)self->PvAttach(), 0xF8FE, 0);
            else {
                float uStick = self->pjoy->uStick;
                if (self->state == 0 ? uStick > 0.1f : uStick > 0.0f) {
                    if (self->pjoy->grfbtn & JOYBTN_R1)
                        SetBentleyState(self, 1);
                    else
                        SetBentleyState(self, 7);
                } else
                    SetBentleyState(self, 0);
            }
            break;
        case 2:
            UpdateJmpBodyState((JMP *)self->PvJmp());
            if (GrfbtnVjoyPressedWithin(self->pjoy, 0x10, 0.15f) && self->FCanUseGadget(self->field_0x1870)) {
                StartSelectedGadget(self);
            }
            break;
        case 3:
            UpdateAttachInput((ATTACH *)self->PvAttach());
            break;
        case 4:
            UpdateZap((JTZAP *)self->PvZap());
            break;
        case 5:
            if (!(self->pjoy->grfbtn & JOYBTN_R1) && FJtInFocusRange(self, 1)) {
                if (FButtonPressedWithin(self->pjoy, 0x40, 0.1f))
                    SetJmpState((JMP *)self->PvJmp(), 1, 0, 0);
                else if (GrfbtnVjoyPressedWithin(self->pjoy, 0x400, 0.15f) && self->FCanUseGadget(3)) {
                    ClearVjoyPresses(self->pjoy, 0x400);
                    StartBinoc((BINOC *)self->PvBinoc(), 0, 0, 0);
                } else if (FButtonPressedWithin(self->pjoy, 0x20, 0.2f))
                    FAttachGroundTarget((ATTACH *)self->PvAttach(), 0xF8FE, 0);
                else if (GrfbtnVjoyPressedWithin(self->pjoy, 0x10, 0.15f) && self->FCanUseGadget(self->field_0x1870)) {
                    StartSelectedGadget(self);
                }
            } else
                SetBentleyState(self, 0);
            break;
        case 13:
            UpdateJtActivePipe((JTPIPE *)self->PvPipe());
            break;
        case 6:
            UpdateBentleyGadget(self);
            break;
        case 8:
            func_001367D8(self);
            break;
        case 12:
            CarryThrow_Update((CARRYTHROW *)self->PvCarry());
            break;
        case 10:
            if (self->field_0x1030 == 0 || FAsegaGone((ASEGA *)self->field_0x1030) == 0) {
                if (self->field_0x1034 != 0 && FSmaRetracted((SMA *)self->field_0x1034) != 0)
                    SetBentleyState(self, 0);
            } else
                SetBentleyState(self, 0);
            break;
        case 14:
            if (g_dtBentleyActiveDelay < g_2dded0.t - self->tState)
                SetBentleyState(self, 0);
            break;
        }
        UpdateBentleyAim(self);
    } while ((unsigned)self->state != stateOld);
}
}
