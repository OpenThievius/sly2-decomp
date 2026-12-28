// SPDX-License-Identifier: GPL-3.0-or-later
#include "jt.h"

extern "C" {
void GoalStack_Clear(GOALSTACK *);
struct PO;
void SetPoPlayable(PO *ppo, int vjoym);
void SetAloAlert(JT *, int, int);
void SetJtPlayable(JT *pjt, int mode) {
    SetPoPlayable(pjt, mode);
    SetAloAlert(pjt, mode == 1 ? 0 : -1, 0);
    if (mode == 1) {
        GoalStack_Clear(pjt->pgoalstack());
    }
}
}
