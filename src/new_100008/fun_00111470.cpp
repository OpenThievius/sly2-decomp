#include "factory.h"
extern char D_002CABD8[];
NEWBASIC *func_00111470()
{
    NEWBASIC *object = (NEWBASIC *)__builtin_new(0x100);
    object->pvtbl = D_002CABD8;
    object->field_0x0 = 0;
    object->psidebag = 0;
    return object;
}
