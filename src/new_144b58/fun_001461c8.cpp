#include "sly2.h"
#include "goals.h"
struct GOAL_1461C8 : GOALPARTNERATTACK {};
extern "C" void Goal_Init(GOAL_1461C8 *);
extern "C" void func_001461C8(GOAL_1461C8 *self)
{
    Goal_Init(self);
    self->state = GOALPARTNERATTACKSTATE_Nil;
}
