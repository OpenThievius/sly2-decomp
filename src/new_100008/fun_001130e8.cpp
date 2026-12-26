#include "sly2.h"
#include "factory.h"
extern char D_002D0A30[];
void *func_001130E8()
{
    NEWBASIC *obj = (NEWBASIC *)__builtin_new(0x50);
    obj->pvtbl = D_002D0A30;
    obj->field_0x0 = 0;
    obj->psidebag = 0;
    return obj;
}
