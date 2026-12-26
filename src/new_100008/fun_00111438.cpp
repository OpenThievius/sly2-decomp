#include "factory.h"
extern char D_002DC550[];
NEWBASIC *func_00111438()
{
    NEWBASIC *object = (NEWBASIC *)__builtin_new(0x180);
    object->pvtbl = D_002DC550;
    object->field_0x0 = 0;
    object->psidebag = 0;
    return object;
}
