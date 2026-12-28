#include "sly2.h"
#include "so.h"
#include "oxa.h"
struct SW;
extern "C" void MarkSoOxaDirty(SO *);
extern SW g_sw;
extern "C" void FreeSwMqList__FP2SWP2MQ(SW *, XP *); /* takes the XP chain; the symbol keeps the record's former name, MQ */
void DiscardSoXps(SO *pso)
{
    if (pso->poxa) {
        MarkSoOxaDirty(pso);
        for (OX *link = pso->poxa->first; link; link = link->next) {
            pso->poxa->owner->Slot54(link->pso);
            link->pso->Slot54(pso->poxa->owner);
            FreeSwMqList__FP2SWP2MQ(&g_sw, link->pxp);
            link->pair->pxp = 0;
            link->pxp = 0;
        }
        pso->Slot54(0);
        FreeSwMqList__FP2SWP2MQ(&g_sw, pso->poxa->own);
        pso->poxa->own = 0;
    }
}
