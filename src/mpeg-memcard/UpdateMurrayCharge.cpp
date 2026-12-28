// SPDX-License-Identifier: GPL-3.0-or-later
#include "murray.h"
#include "clock.h"
#include "joy.h"
#include "types.h"
struct JUMPER;
extern "C" {
extern float RO_002C0A30, RO_002C0A34;
s32 FAsegaGone(ASEGA *asega);
s32 FJumperDone(struct JUMPER *pjumper);
void SetMurrayState(MURRAY *, int);
void UpdateJumper(JUMPER *);
void UpdateMurrayCharge(MURRAY *pmurray) {
    int stateStart;
    for (;;) {
        stateStart = pmurray->field_0x1840;
        switch (stateStart) {
        case 0:
            if (pmurray->field_0x1030 == 0 || FAsegaGone((ASEGA *)pmurray->field_0x1030) != 0)
                SetMurrayChargeState(pmurray, 1);
            break;
        case 1:
            if (pmurray->field_0x1030 == 0 || FAsegaGone((ASEGA *)pmurray->field_0x1030) != 0) {
                SetMurrayState(pmurray, MURRAYS_Stand);
            } else if (pmurray->field_0x1908 != 0) {
                SetMurrayChargeState(pmurray, 2);
            } else if (pmurray->field_0x1AC0 == 0 && g_2dded0.t - pmurray->field_0x1844 > RO_002C0A30) {
                SetMurrayChargeState(pmurray, 3);
            }
            break;
        case 2:
            if (pmurray->jumper == 0 || FJumperDone(pmurray->jumper) != 0) {
                if (pmurray->field_0x1AC0 != 0)
                    SetMurrayChargeState(pmurray, 0);
                else
                    SetMurrayState(pmurray, MURRAYS_Stand);
            } else {
                UpdateJumper(pmurray->jumper);
            }
            break;
        case 3:
            if (pmurray->field_0x1030 == 0 || FAsegaGone((ASEGA *)pmurray->field_0x1030) != 0) {
                SetMurrayState(pmurray, MURRAYS_Stand);
            } else if (g_2dded0.t - pmurray->field_0x1844 > RO_002C0A34) {
                JOY *pjoy = pmurray->pjoy;
                if (pjoy->vjoym == 1 && pjoy->uStick > 0.0f)
                    SetMurrayState(pmurray, MURRAYS_Stand);
            }
            break;
        }
        if (pmurray->field_0x1840 == stateStart || pmurray->field_0x1840 == -1)
            break;
    }
}
}
