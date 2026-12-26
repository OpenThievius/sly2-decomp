#include "factory.h"
extern char D_002CF378[];
NEWBASIC *func_00112D38()
{
    NEWBASIC *object = (NEWBASIC *)__builtin_new(0x100);
    object->pvtbl = D_002CF378;
    object->field_0x0 = 0;
    object->psidebag = 0;
    return object;
}
