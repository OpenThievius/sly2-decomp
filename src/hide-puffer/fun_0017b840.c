/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "sly2.h"
struct GOAL;

struct GOALB2;

void func_0017B8B0(struct GOALB2 *pgoal, int state);
void Goal_Activate(struct GOAL *pgoal);

void func_0017B840(struct GOAL *pgoal) {
    Goal_Activate(pgoal);
    func_0017B8B0((struct GOALB2 *)pgoal, 0);
}
