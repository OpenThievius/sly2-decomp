#include "sly2.h"
#include "tank.h"
extern "C" void ClonePo(PO *ppo, PO *ppoSource);

extern "C" void CloneTank(TANK *ptank, TANK *ptankBase)
{
    ClonePo(ptank, ptankBase);
    if (ptank->field_0x1D0 == ptankBase)
        ptank->field_0x1D0 = ptank;
}
