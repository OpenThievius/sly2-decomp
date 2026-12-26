#include "sly2.h"
#include "factory.h"
extern char D_002D91E0[];
void *func_00112F20()
{
    NEWBASIC *obj = (NEWBASIC *)__builtin_new(0x60);
    obj->pvtbl = D_002D91E0;
    obj->field_0x0 = 0;
    obj->psidebag = 0;
    return obj;
}
