#include "factory.h"
extern char D_002CD5B8[];
NEWBASIC *func_00112A88()
{
    NEWBASIC *object = (NEWBASIC *)__builtin_new(0x10B0);
    object->pvtbl = D_002CD5B8;
    object->field_0x0 = 0;
    object->psidebag = 0;
    return object;
}
