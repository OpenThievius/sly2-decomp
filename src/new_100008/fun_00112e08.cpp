#include "sly2.h"
#include "factory.h"
extern char D_002D93C0[];
void *func_00112E08()
{
    NEWBASIC *obj = (NEWBASIC *)__builtin_new(0x70);
    obj->pvtbl = D_002D93C0;
    obj->field_0x0 = 0;
    obj->psidebag = 0;
    return obj;
}
