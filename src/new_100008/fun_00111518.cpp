#include "factory.h"
extern char D_002D9F70[];
NEWBASIC *func_00111518()
{
    NEWBASIC *object = (NEWBASIC *)__builtin_new(0x120);
    object->pvtbl = D_002D9F70;
    object->field_0x0 = 0;
    object->psidebag = 0;
    return object;
}
