/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "clock.h"
#include "jtview.h"

void Goal_MarkActive(struct GOALPARTNERATTACK *pgoal);
void Goal_MarkInactive(struct GOALPARTNERATTACK *pgoal);

void func_00146158(struct GOALPARTNERATTACK *pgoal, s32 state) {
    s32 stateOld = pgoal->state;
    if (state != stateOld) {
        if (stateOld == GOALPARTNERATTACKSTATE_Attack) {
            Goal_MarkInactive(pgoal);
        }
        pgoal->state = state;
        pgoal->tState = g_2dded0.t;
        if (state == GOALPARTNERATTACKSTATE_Attack) {
            Goal_MarkActive(pgoal);
        }
    }
}
