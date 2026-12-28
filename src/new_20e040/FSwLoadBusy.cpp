#include "sw.h"
extern SW g_sw;
extern int B_00443740;
extern "C" int FSwLoadBusy(struct SW *psw)
{
    if (g_sw.fLoadPending != 0) return 1;
    return B_00443740 == 1;
}
