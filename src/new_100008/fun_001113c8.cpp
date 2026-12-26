#include "factory.h"
extern char D_002D3200[];
NEWBASIC *func_001113C8()
{
    NEWBASIC *object = (NEWBASIC *)__builtin_new(0xF0);
    object->pvtbl = D_002D3200;
    object->field_0x0 = 0;
    object->psidebag = 0;
    return object;
}
