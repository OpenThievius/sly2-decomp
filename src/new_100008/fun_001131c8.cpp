#include "sly2.h"
#include "factory.h"
extern char D_002D0830[];
void *func_001131C8()
{
    NEWBASIC *obj = (NEWBASIC *)__builtin_new(0xC0);
    obj->pvtbl = D_002D0830;
    obj->field_0x0 = 0;
    obj->psidebag = 0;
    return obj;
}
