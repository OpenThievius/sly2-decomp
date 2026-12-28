/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "jtview.h"

void Goal_Deactivate(struct GOAL *goal);

void func_00146758(struct GOALPARTNERATTACK *pgoal) {
    Goal_Deactivate((struct GOAL *)pgoal);
    GOAL_JT(pgoal)->fFocusBusy &= ~1;
}
