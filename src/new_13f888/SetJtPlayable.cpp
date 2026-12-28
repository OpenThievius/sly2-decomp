// SPDX-License-Identifier: GPL-3.0-or-later
#include "jt.h"

extern "C" {
void GoalStack_Clear(GOALSTACK *);
struct PO;
void SetPoPlayable(PO *ppo, int vjoym);
extern "C" void SetAloAlert(struct BASIC *palo, s32 arg0, struct BYTES8 *arg1);
void SetJtPlayable(JT *pjt, int mode) {
    SetPoPlayable(pjt, mode);
    SetAloAlert(pjt, mode == 1 ? 0 : -1, 0);
    if (mode == 1) {
        GoalStack_Clear(pjt->pgoalstack());
    }
}
}
