#include "sly2.h"
#include "goals.h"
struct GOAL_145CD0 : GOALPARTNERATTACK {};
extern "C" void func_001EEF68(GOAL_145CD0 *);
extern "C" void func_00145CD0(GOAL_145CD0 *self)
{
    func_001EEF68(self);
    self->state = GOALPARTNERATTACKSTATE_Nil;
}
