#include "factory.h"
extern char D_002DC890[];
NEWBASIC *func_00111400()
{
    NEWBASIC *object = (NEWBASIC *)__builtin_new(0xE0);
    object->pvtbl = D_002DC890;
    object->field_0x0 = 0;
    object->psidebag = 0;
    return object;
}
