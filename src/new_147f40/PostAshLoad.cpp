#include "sw.h"
#include "button.h"
extern "C" SW B_003DD490;
extern "C" LO *PloFindSwObject_thunk(SW *, int, int, void *);
/* ASHLIST under its own name, so PostAshLoad keeps its symbol */
struct ASHLISTLOADED : ASHLIST {};

void PostAshLoad(ASHLISTLOADED *list, void *owner)
{
    for (int index = 0; index < (s32)list->count; index++) {
        ASHENTRY *pentry = &list->aentry[index];
        LO *obj = PloFindSwObject_thunk(&B_003DD490, 4, pentry->oid, owner);
        if (obj != 0) {
            pentry->plo = obj;
            obj->Remove();
        } else {
            pentry->plo = 0;
        }
    }
}
