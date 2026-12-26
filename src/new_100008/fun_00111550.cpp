#include "factory.h"
extern char D_002CE118[];
NEWBASIC *func_00111550()
{
    NEWBASIC *object = (NEWBASIC *)__builtin_new(0x110);
    object->pvtbl = D_002CE118;
    object->field_0x0 = 0;
    object->psidebag = 0;
    return object;
}
