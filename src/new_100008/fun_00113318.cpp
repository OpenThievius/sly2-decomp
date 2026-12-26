#include "sly2.h"
#include "factory.h"
extern char D_002CC4C0[];
void *func_00113318()
{
    NEWBASIC *obj = (NEWBASIC *)__builtin_new(0xE0);
    obj->pvtbl = D_002CC4C0;
    obj->field_0x0 = 0;
    obj->psidebag = 0;
    return obj;
}
