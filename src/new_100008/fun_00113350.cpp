#include "sly2.h"
#include "factory.h"
extern char D_002CF7F8[];
void *func_00113350()
{
    NEWBASIC *obj = (NEWBASIC *)__builtin_new(0x60);
    obj->pvtbl = D_002CF7F8;
    obj->field_0x0 = 0;
    obj->psidebag = 0;
    return obj;
}
