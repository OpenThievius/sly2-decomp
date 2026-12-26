#include "factory.h"
extern char D_002CAD78[];
NEWBASIC *func_001127E8()
{
    NEWBASIC *object = (NEWBASIC *)__builtin_new(0xC0);
    object->pvtbl = D_002CAD78;
    object->field_0x0 = 0;
    object->psidebag = 0;
    return object;
}
