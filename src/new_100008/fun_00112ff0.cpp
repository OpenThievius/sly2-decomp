#include "sly2.h"
#include "factory.h"
extern char D_002CA490[];
void *func_00112FF0()
{
    NEWBASIC *obj = (NEWBASIC *)__builtin_new(0x30);
    obj->pvtbl = D_002CA490;
    obj->field_0x0 = 0;
    obj->psidebag = 0;
    return obj;
}
