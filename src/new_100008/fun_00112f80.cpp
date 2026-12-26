#include "sly2.h"
#include "factory.h"
extern char D_002DA9D0[];
void *func_00112F80()
{
    NEWBASIC *obj = (NEWBASIC *)__builtin_new(0x40);
    obj->pvtbl = D_002DA9D0;
    obj->field_0x0 = 0;
    obj->psidebag = 0;
    return obj;
}
