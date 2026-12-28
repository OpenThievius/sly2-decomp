/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goalb9.h"
#include "sly2.h"

void func_0017D058(struct GOALB9 *pgoal, s32 state);
void Goal_Activate(struct GOALB9 *pgoal);

void func_0017CEA0(struct GOALB9 *pgoal) {
    Goal_Activate(pgoal);
    func_0017D058(pgoal, 0);
}
