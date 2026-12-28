#include "types.h"
#include "ps2inline.h"
#include "vehicle.h"
#include "crv.h"
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
/* rewinds the path and puts its points at the vehicle's height */
extern "C" void func_001D2420(VEHICLE *pvehicle)
{
    pvehicle->sPath = 0.0f;
    QW pos = PosLoWorld(pvehicle);
    for (int index = 0; index < pvehicle->pcrv->ccv; index++)
        ((VECTOR *)pvehicle->pcrv->apos)[index].z = LaneZInGeneralRegister(pos);
}
