#include "sly2.h"
#include "factory.h"
extern char D_002D09B0[];
void *func_00113158()
{
    NEWBASIC *obj = (NEWBASIC *)__builtin_new(0xC0);
    obj->pvtbl = D_002D09B0;
    obj->field_0x0 = 0;
    obj->psidebag = 0;
    return obj;
}
