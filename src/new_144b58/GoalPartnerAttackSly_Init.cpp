#include "sly2.h"
#include "goals.h"
struct GOAL_1466C0 : GOALPARTNERATTACK {};
extern "C" void Goal_Init(GOAL *pgoal);
extern "C" void GoalPartnerAttackSly_Init(GOAL_1466C0 *self)
{
    Goal_Init(self);
    self->state = GOALPARTNERATTACKSTATE_Nil;
}
