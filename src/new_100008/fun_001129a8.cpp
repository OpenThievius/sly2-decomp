#include "factory.h"
extern char D_002CE2F8[];
NEWBASIC *func_001129A8()
{
    NEWBASIC *object = (NEWBASIC *)__builtin_new(0x70);
    object->pvtbl = D_002CE2F8;
    object->field_0x0 = 0;
    object->psidebag = 0;
    return object;
}
