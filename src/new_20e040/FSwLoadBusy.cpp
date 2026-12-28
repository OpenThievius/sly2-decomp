#include "sw.h"
extern SW B_003DD490;
extern int B_00443740;
extern "C" int FSwLoadBusy(struct SW *psw)
{
    if (B_003DD490.fLoadPending != 0) return 1;
    return B_00443740 == 1;
}
