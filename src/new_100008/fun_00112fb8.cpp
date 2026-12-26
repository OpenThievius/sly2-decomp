#include "sly2.h"
#include "factory.h"
extern char D_002C94A0[];
void *func_00112FB8()
{
    NEWBASIC *obj = (NEWBASIC *)__builtin_new(0xB0);
    obj->pvtbl = D_002C94A0;
    obj->field_0x0 = 0;
    obj->psidebag = 0;
    return obj;
}
