#include "factory.h"
extern char D_002D8C48[];
NEWBASIC *func_00112900()
{
    NEWBASIC *object = (NEWBASIC *)__builtin_new(0xB0);
    object->pvtbl = D_002D8C48;
    object->field_0x0 = 0;
    object->psidebag = 0;
    return object;
}
