#include "sly2.h"
#include "sw.h"
#include "blot.h"
extern SW B_003DD490;
extern "C" void PostBlotLoad(BLOT *);
extern "C" TASK *PloFindSwObject_thunk(SW *, int, int, int);

extern "C" void JobBlot_PostLoad(JOBBLOT *blot)
{
    int itask = 0;
    PostBlotLoad(blot);
    for (; itask < blot->ctaskRequired; itask++) {
        TASK *ptask = PloFindSwObject_thunk(&B_003DD490, 5, blot->ataskRequired[itask].oid, 0);
        if (ptask)
            blot->ataskRequired[itask].ptask = ptask;
    }
    for (itask = 0; itask < blot->ctaskOptional; itask++) {
        TASK *ptask = PloFindSwObject_thunk(&B_003DD490, 5, blot->ataskOptional[itask].oid, 0);
        if (ptask)
            blot->ataskOptional[itask].ptask = ptask;
    }
}
