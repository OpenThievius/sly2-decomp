#include "factory.h"
extern char D_002D97A8[];
NEWBASIC *func_00112858()
{
    NEWBASIC *object = (NEWBASIC *)__builtin_new(0x80);
    object->pvtbl = D_002D97A8;
    object->field_0x0 = 0;
    object->psidebag = 0;
    return object;
}
