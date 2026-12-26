#include "factory.h"
extern char D_002CF880[];
NEWBASIC *func_001128C8()
{
    NEWBASIC *object = (NEWBASIC *)__builtin_new(0x60);
    object->pvtbl = D_002CF880;
    object->field_0x0 = 0;
    object->psidebag = 0;
    return object;
}
