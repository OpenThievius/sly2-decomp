// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly.h"
#include "joy.h"
struct JMP;
extern "C" {
s32 FButtonPressedWithin(struct JOY *pjoy, u32 grfbtn, f32 dt);
void SetJmpState(JMP *pjmp, int kind, int param, void *pvBody);
void SetJtState(SLY *psly, int jtsNew, int jtbsNew);
void SetJtJtcs(SLY *psly, int jtcs);
int ChooseJtCaneSwing(SLY *psly);
int ChooseJtCaneAlternateSwing(SLY *psly);
}
extern "C" void UpdateJtCaneInput(SLY *psly)
{
    int fSwing;
    if (psly->jtcs < JTCS_CANE_ALTERNATE) {
        if (psly->jtcs >= JTCS_CANE_SWING_FIRST && !(psly->pjoy->grfbtn & JOYBTN_Square)) {
            psly->field_0x18EC = 0;
        }
    }
    fSwing = 0;
    switch (psly->jts) {
    case 3:
    case 21:
    case 22:
        if (FButtonPressedWithin(psly->pjoy, JOYBTN_Square, 0.0f)) {
            SetJmpState((JMP *)psly->PvJmp(), 0, 0, 0);
        }
        break;
    case 7:
        if (psly->attachKind < 5) {
            fSwing = psly->attachKind >= 3;
        }
        break;
    case 5: {
        int jtbs = psly->field_0x18D0;
        if (jtbs >= 6) {
            if (jtbs >= 8) {
                if (jtbs >= 10) {
                    goto swing;
                }
                return;
            } else {
                if (!(psly->pjoy->grfbtn & JOYBTN_Square)) {
                    if (psly->field_0x18E8) {
                        SetJtState(psly, 5, 8);
                    } else {
                        SetJtState(psly, 5, 4);
                    }
                }
                break;
            }
        }
    }
    case 0:
    case 1:
    case 10:
    case 12:
    swing:
        fSwing = 1;
        break;
    }
    if (!fSwing) {
        return;
    }
    switch (psly->jtcs) {
    case -1:
        break;
    case 0xC: case 0xD: case 0xE: case 0xF: case 0x10: case 0x11:
    case 0x12: case 0x13: case 0x14: case 0x15: case 0x16: case 0x17:
        if (!psly->field_0x18E4) {
            return;
        }
        break;
    default:
        return;
    }
    if (FButtonPressedWithin(psly->pjoy, JOYBTN_Triangle, 0.35f)) {
        SetJtJtcs(psly, -1);
        SetJtJtcs(psly, ChooseJtCaneAlternateSwing(psly));
    } else if (FButtonPressedWithin(psly->pjoy, JOYBTN_Square, 0.35f)) {
        SetJtJtcs(psly, -1);
        SetJtJtcs(psly, ChooseJtCaneSwing(psly));
    }
}
