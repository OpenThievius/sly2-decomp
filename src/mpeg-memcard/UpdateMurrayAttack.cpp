// SPDX-License-Identifier: GPL-3.0-or-later
#include "murray.h"
#include "joy.h"

extern "C" {
s32 FAsegaGone(ASEGA *asega);
s32 FButtonPressedWithin(struct JOY *pjoy, u32 grfbtn, f32 dt);
int FMurrayAttackCanChain(MURRAY *pmurray);
void SetMurrayState(MURRAY *pmurray, int state);
void EndMurrayAttack(MURRAY *pmurray);

void UpdateMurrayAttack(MURRAY *pmurray)
{
    s32 attackStatePrevious;
    for (;;) {
        attackStatePrevious = pmurray->field_0x1810;
        if (pmurray->field_0x1030 == 0 || FAsegaGone((ASEGA *)pmurray->field_0x1030) != 0) {
            SetMurrayState(pmurray, MURRAYS_Stand);
        } else {
            switch (pmurray->field_0x1810) {
            case 0:
            case 1:
                if (FMurrayAttackCanChain(pmurray) && FButtonPressedWithin(pmurray->pjoy, 0x80, 0.25f)) {
                    SetMurrayAttackState(pmurray, pmurray->field_0x1810 == 0);
                } else if ((!FMurrayAttackCanChain(pmurray) || !FMurrayTryGrabGuard(pmurray)) && pmurray->field_0x181C != 0
                           && pmurray->pjoy->uStick > 0.0f) {
                    EndMurrayAttack(pmurray);
                }
                break;
            case 2:
            case 3:
                if (FMurrayAttackCanChain(pmurray) && FButtonPressedWithin(pmurray->pjoy, 0x10, 0.25f)) {
                    SetMurrayAttackState(pmurray, pmurray->field_0x1810 == 2 ? 3 : 2);
                } else if ((!FMurrayAttackCanChain(pmurray) || !FMurrayTryGrabGuard(pmurray)) && pmurray->field_0x181C != 0
                           && pmurray->pjoy->uStick > 0.0f) {
                    EndMurrayAttack(pmurray);
                }
                break;
            }
        }
        if (pmurray->field_0x1810 == attackStatePrevious || pmurray->field_0x1810 == -1)
            break;
    }
}
}
