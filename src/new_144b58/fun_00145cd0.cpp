#include "sly2.h"
#include "goals.h"
struct GOAL_145CD0 : GOALPARTNERATTACK {};
extern "C" void Goal_Init(GOAL_145CD0 *);
extern "C" void func_00145CD0(GOAL_145CD0 *self)
{
    Goal_Init(self);
    self->state = GOALPARTNERATTACKSTATE_Nil;
}
