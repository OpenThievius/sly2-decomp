#include "types.h"
#include "goals.h"
extern "C" void func_001EEF68(GOALNOTICE *);
extern "C" void AddGuardSgs(void *, int);
void func_00175758(GOALNOTICE *obj)
{
    func_001EEF68(obj);
    AddGuardSgs(obj->pstep, 0x1D);
    obj->state = -1;
}
