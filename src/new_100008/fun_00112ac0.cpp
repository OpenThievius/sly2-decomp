#include "factory.h"
extern char D_002CDA10[];
NEWBASIC *func_00112AC0()
{
    NEWBASIC *object = (NEWBASIC *)__builtin_new(0x60);
    object->pvtbl = D_002CDA10;
    object->field_0x0 = 0;
    object->psidebag = 0;
    return object;
}
