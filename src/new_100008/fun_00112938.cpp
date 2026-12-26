#include "factory.h"
extern char D_002DCF00[];
NEWBASIC *func_00112938()
{
    NEWBASIC *object = (NEWBASIC *)__builtin_new(0x900);
    object->pvtbl = D_002DCF00;
    object->field_0x0 = 0;
    object->psidebag = 0;
    return object;
}
