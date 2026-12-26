#include "factory.h"
extern char D_002CA300[];
NEWBASIC *func_00112820()
{
    NEWBASIC *object = (NEWBASIC *)__builtin_new(0xE0);
    object->pvtbl = D_002CA300;
    object->field_0x0 = 0;
    object->psidebag = 0;
    return object;
}
