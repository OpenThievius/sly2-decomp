#include "types.h"
#include "goals.h"
extern "C" void func_001EEF68(GOALANIM *);
void func_00174920(GOALANIM *obj)
{
    func_001EEF68(obj);
    obj->sgs = 0;
    obj->state = -1;
}
