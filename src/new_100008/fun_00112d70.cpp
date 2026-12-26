#include "sly2.h"
#include "factory.h"
extern char D_002CF1E8[];
void *func_00112D70()
{
    NEWBASIC *obj = (NEWBASIC *)__builtin_new(0x110);
    obj->pvtbl = D_002CF1E8;
    obj->field_0x0 = 0;
    obj->psidebag = 0;
    return obj;
}
