#include "factory.h"
extern char D_002CFA90[];
NEWBASIC *func_00112A18()
{
    NEWBASIC *object = (NEWBASIC *)__builtin_new(0xB0);
    object->pvtbl = D_002CFA90;
    object->field_0x0 = 0;
    object->psidebag = 0;
    return object;
}
