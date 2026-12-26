#include "sly2.h"
#include "factory.h"
extern char D_002D9480[];
void *func_00113028()
{
    NEWBASIC *obj = (NEWBASIC *)__builtin_new(0x30);
    obj->pvtbl = D_002D9480;
    obj->field_0x0 = 0;
    obj->psidebag = 0;
    return obj;
}
