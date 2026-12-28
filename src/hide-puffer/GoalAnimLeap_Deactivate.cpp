// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
extern "C" void GoalAnimLeap_SetState(void *, int);
extern "C" void GoalAnim_Deactivate(void *);
extern "C" void GoalAnimLeap_Deactivate(void *pgoal)
{
    GoalAnimLeap_SetState(pgoal, -1);
    GoalAnim_Deactivate(pgoal);
}
