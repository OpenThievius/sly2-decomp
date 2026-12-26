#include "factory.h"
extern char D_002CA9F0[];
NEWBASIC *func_001114A8()
{
    NEWBASIC *object = (NEWBASIC *)__builtin_new(0x140);
    object->pvtbl = D_002CA9F0;
    object->field_0x0 = 0;
    object->psidebag = 0;
    return object;
}
