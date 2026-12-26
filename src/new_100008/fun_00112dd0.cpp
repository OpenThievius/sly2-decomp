#include "sly2.h"
#include "factory.h"
extern char D_002D9768[];
void *func_00112DD0()
{
    NEWBASIC *obj = (NEWBASIC *)__builtin_new(0x50);
    obj->pvtbl = D_002D9768;
    obj->field_0x0 = 0;
    obj->psidebag = 0;
    return obj;
}
