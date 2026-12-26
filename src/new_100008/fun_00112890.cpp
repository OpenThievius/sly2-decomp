#include "factory.h"
extern char D_002D7F40[];
NEWBASIC *func_00112890()
{
    NEWBASIC *object = (NEWBASIC *)__builtin_new(0xC0);
    object->pvtbl = D_002D7F40;
    object->field_0x0 = 0;
    object->psidebag = 0;
    return object;
}
