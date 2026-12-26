#include "types.h"
#include "goals.h"
extern "C" void func_001EEF68(GOALBRAIN *);
void GoalBrain_Init(GOALBRAIN *obj)
{
    func_001EEF68(obj);
    obj->cmd.type = -1;
}
