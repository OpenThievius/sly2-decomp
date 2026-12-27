#include "oxa.h"
#include "so.h"
extern "C" int GetSoNoXpsAll(SO *pso)
{
    if (pso->poxa == 0)
        return 1;
    return (int)(pso->poxa->grf >> OXA_GRF_NOXPS_BIT) & 1;
}
