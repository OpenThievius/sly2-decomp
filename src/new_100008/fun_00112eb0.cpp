#include "sly2.h"
#include "factory.h"
extern char D_002D92A0[];
void *func_00112EB0()
{
    NEWBASIC *obj = (NEWBASIC *)__builtin_new(0x80);
    obj->pvtbl = D_002D92A0;
    obj->field_0x0 = 0;
    obj->psidebag = 0;
    return obj;
}
