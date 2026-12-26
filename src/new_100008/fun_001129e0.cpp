#include "factory.h"
extern char D_002C94E0[];
NEWBASIC *func_001129E0()
{
    NEWBASIC *object = (NEWBASIC *)__builtin_new(0x60);
    object->pvtbl = D_002C94E0;
    object->field_0x0 = 0;
    object->psidebag = 0;
    return object;
}
