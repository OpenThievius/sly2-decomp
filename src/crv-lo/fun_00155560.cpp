#include "sly2.h"
#include "goal.h"
#include "goalpost.h"
extern "C" void func_001EEF68(GOALPOSTRUN *);
extern "C" void AddGuardSgs(void *, int);
void func_00155560(GOALPOSTRUN *self)
{
    func_001EEF68(self);
    AddGuardSgs(((void *)self->pstep), 0x22);
    self->state = -1;
}
