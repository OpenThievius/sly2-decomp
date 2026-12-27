#include "po.h"
#include "sw.h"

extern "C" int FSwHandsOff(SW *);
extern "C" SW B_003DD490;
extern "C" int g_2e1e00;

extern "C" int FInvulnerablePo(PO *ppo)
{
    if ((g_2e1e00 & 1) != 0 || FSwHandsOff(&B_003DD490))
        return 1;
    return 0;
}
