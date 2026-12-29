// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
struct GOALGRAB;
extern "C" void GoalAnimLeap_SetState(GOALGRAB *pgoal, int state);
extern "C" void GoalAnim_Deactivate(struct GOALANIM *goal);
extern "C" void GoalAnimLeap_Deactivate(GOALGRAB *pgoal)
{
    GoalAnimLeap_SetState(pgoal, -1);
    GoalAnim_Deactivate((GOALANIM *)pgoal);
}
