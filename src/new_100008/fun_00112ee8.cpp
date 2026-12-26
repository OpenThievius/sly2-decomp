#include "sly2.h"
#include "factory.h"
extern char D_002D9240[];
void *func_00112EE8()
{
    NEWBASIC *obj = (NEWBASIC *)__builtin_new(0x70);
    obj->pvtbl = D_002D9240;
    obj->field_0x0 = 0;
    obj->psidebag = 0;
    return obj;
}
