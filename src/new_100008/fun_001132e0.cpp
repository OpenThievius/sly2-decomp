#include "sly2.h"
#include "factory.h"
extern char D_002D06A0[];
void *func_001132E0()
{
    NEWBASIC *obj = (NEWBASIC *)__builtin_new(0xF0);
    obj->pvtbl = D_002D06A0;
    obj->field_0x0 = 0;
    obj->psidebag = 0;
    return obj;
}
