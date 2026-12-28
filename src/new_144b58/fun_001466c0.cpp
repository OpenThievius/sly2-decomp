#include "sly2.h"
#include "goals.h"
struct GOAL_1466C0 : GOALPARTNERATTACK {};
extern "C" void Goal_Init(GOAL_1466C0 *);
extern "C" void func_001466C0(GOAL_1466C0 *self)
{
    Goal_Init(self);
    self->state = GOALPARTNERATTACKSTATE_Nil;
}
