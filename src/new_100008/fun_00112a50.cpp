#include "factory.h"
extern char D_002DA840[];
NEWBASIC *func_00112A50()
{
    NEWBASIC *object = (NEWBASIC *)__builtin_new(0xD0);
    object->pvtbl = D_002DA840;
    object->field_0x0 = 0;
    object->psidebag = 0;
    return object;
}
