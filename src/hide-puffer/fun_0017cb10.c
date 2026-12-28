/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "sly2.h"
struct GOAL;

struct GOALB8;

void func_0017CD00(struct GOALB8 *pgoal, int state);
void Goal_Activate(struct GOAL *pgoal);

void func_0017CB10(struct GOAL *pgoal) {
    Goal_Activate(pgoal);
    func_0017CD00((struct GOALB8 *)pgoal, 0);
}
