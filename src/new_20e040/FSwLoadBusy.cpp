#include "sw.h"
extern SW g_sw;
extern int g_wipe;
extern "C" int FSwLoadBusy(struct SW *psw)
{
    if (g_sw.fLoadPending != 0) return 1;
    return g_wipe == 1;
}
