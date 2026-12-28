/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"

void func_0017E580(struct GOALFOLLOWROUTE *pgoal);
void Goal_Activate(struct GOALFOLLOWROUTE *pgoal);
void Goal_MarkActive(struct GOALFOLLOWROUTE *pgoal);

void func_0017E3D8(struct GOALFOLLOWROUTE *pgoal) {
    Goal_Activate(pgoal);
    Goal_MarkActive(pgoal);
    func_0017E580(pgoal);
}
