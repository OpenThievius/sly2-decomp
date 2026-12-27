#include "sly2.h"
#include "so.h"
#include "oxa.h"
struct SW;
extern "C" void func_001F4BF8(SO *);
extern SW B_003DD490;
extern "C" void FreeSwMqList__FP2SWP2MQ(SW *, XP *); /* takes the XP chain; the symbol keeps the record's former name, MQ */
void DiscardSoXps(SO *pso)
{
    if (pso->poxa) {
        func_001F4BF8(pso);
        for (OX *link = pso->poxa->first; link; link = link->next) {
                pso->poxa->owner->Slot54(link->pso);
                link->pso->Slot54(pso->poxa->owner);
                FreeSwMqList__FP2SWP2MQ(&B_003DD490, link->pxp);
                link->pair->pxp = 0;
                link->pxp = 0;
        }
        pso->Slot54(0);
        FreeSwMqList__FP2SWP2MQ(&B_003DD490, pso->poxa->own);
        pso->poxa->own = 0;
    }
}
