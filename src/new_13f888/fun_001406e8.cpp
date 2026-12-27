// SPDX-License-Identifier: GPL-3.0-or-later
#include "jt.h"

extern "C" {
void GoalStack_Clear(GOALSTACK *);
struct PO;
void SetPoPlayable(PO *ppo, int vjoym);
void func_001F82B8(JT *, int, int);
void func_001406E8(JT *pjt, int mode) {
    SetPoPlayable(pjt, mode);
    func_001F82B8(pjt, mode == 1 ? 0 : -1, 0);
    if (mode == 1) {
        GoalStack_Clear(pjt->pgoalstack());
    }
}
}
