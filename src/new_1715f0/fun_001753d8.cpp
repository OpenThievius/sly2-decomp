#include "types.h"
#include "goals.h"
extern "C" void func_001EEF68(GOALREACT *);
extern "C" void AddGuardSgs(void *, int);
void func_001753D8(GOALREACT *obj)
{
    func_001EEF68(obj);
    AddGuardSgs(obj->pstep, 0x18);
    obj->state = -1;
}
