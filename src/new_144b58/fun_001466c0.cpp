#include "sly2.h"
#include "goals.h"
struct GOAL_1466C0 : GOALPARTNERATTACK {};
extern "C" void func_001EEF68(GOAL_1466C0 *);
extern "C" void func_001466C0(GOAL_1466C0 *self)
{
    func_001EEF68(self);
    self->state = GOALPARTNERATTACKSTATE_Nil;
}
