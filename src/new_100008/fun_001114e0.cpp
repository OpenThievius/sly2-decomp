#include "factory.h"
extern char D_002D4F80[];
NEWBASIC *func_001114E0()
{
    NEWBASIC *object = (NEWBASIC *)__builtin_new(0x130);
    object->pvtbl = D_002D4F80;
    object->field_0x0 = 0;
    object->psidebag = 0;
    return object;
}
