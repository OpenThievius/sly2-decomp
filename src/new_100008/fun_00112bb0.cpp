#include "factory.h"
extern char D_002DA3D8[];
NEWBASIC *func_00112BB0()
{
    NEWBASIC *object = (NEWBASIC *)__builtin_new(0x60);
    object->pvtbl = D_002DA3D8;
    object->field_0x0 = 0;
    object->psidebag = 0;
    return object;
}
