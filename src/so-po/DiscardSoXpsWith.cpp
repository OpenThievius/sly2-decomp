#include "sly2.h"
#include "xp.h"
struct SW;
extern "C" void WakeSo(void);
extern "C" void FreeSwMqList__FP2SWP2MQ(SW *psw, XP *pxp);
extern "C" SW g_sw;

extern "C" void DiscardSoXpsWith(SO *a, SO *b, XP **link)
{
    XP *freed = 0;
    XP *node;
    while ((node = *link) != 0) {
        int ixpd = node->axpd[0].psoRoot == a;
        if (node->axpd[ixpd].psoRoot == b) {
            *link = node->pxpNext;
            node->pxpNext = freed;
            freed = node;
        } else {
            link = &node->pxpNext;
        }
    }
    if (freed != 0) {
        WakeSo();
        FreeSwMqList__FP2SWP2MQ(&g_sw, freed);
    }
}
