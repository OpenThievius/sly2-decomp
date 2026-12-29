#include "po.h"
#include "sw.h"

extern "C" int FSwHandsOff(SW *);
extern "C" SW g_sw;
extern "C" int g_2e1e00;

extern "C" int FInvulnerablePo(PO *ppo)
{
    if ((g_2e1e00 & 1) != 0 || FSwHandsOff(&g_sw))
        return 1;
    return 0;
}
