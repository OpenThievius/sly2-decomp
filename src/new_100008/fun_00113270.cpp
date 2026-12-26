#include "sly2.h"
#include "factory.h"
extern char D_002D05A0[];
void *func_00113270()
{
    NEWBASIC *obj = (NEWBASIC *)__builtin_new(0x60);
    obj->pvtbl = D_002D05A0;
    obj->field_0x0 = 0;
    obj->psidebag = 0;
    return obj;
}
