#include "sly2.h"
#include "goals.h"
struct GOAL_1461C8 : GOALPARTNERATTACK {};
extern "C" void Goal_Init(GOAL *pgoal);
extern "C" void GoalPartnerAttackBentley_Init(GOAL_1461C8 *self)
{
    Goal_Init(self);
    self->state = GOALPARTNERATTACKSTATE_Nil;
}
