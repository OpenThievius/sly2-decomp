/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "jtview.h"

void AdjustStepXps(struct STEP *step);
struct MQOWNER;
void func_00199298(struct MQOWNER *powner);

void func_00140D70(struct JTVIEW *pjt) {
    AdjustStepXps((struct STEP *)pjt);
    if (pjt->jmpState != -1) {
        func_00199298((struct MQOWNER *)pjt->jmp);
    }
}
