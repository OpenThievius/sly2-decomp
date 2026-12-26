#include "sly2.h"
#include "sw.h"
#include "blot.h"
extern SW B_003DD490;
extern "C" void PostBlotLoad(BLOT *);
extern "C" TASK *PloFindSwObject_thunk(SW *, int, int, int);


extern "C" void JobBlot_PostLoad(JOBBLOT *blot)
{
    int index = 0;
    PostBlotLoad(blot);
    for (; index < blot->ctaskA; index++) {
        TASK *found = PloFindSwObject_thunk(&B_003DD490, 5, blot->ataskA[index].oid, 0);
        if (found)
            blot->ataskA[index].ptask = found;
    }
    for (index = 0; index < blot->ctaskB; index++) {
        TASK *found = PloFindSwObject_thunk(&B_003DD490, 5, blot->ataskB[index].oid, 0);
        if (found)
            blot->ataskB[index].ptask = found;
    }
}
