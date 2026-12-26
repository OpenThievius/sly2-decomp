#include "types.h"
#include "ps2inline.h"
#include "vehicle.h"
#include "crv.h"
extern "C" QW PosLoWorld(void *);
void func_001D2420(VEHICLE *pvehicle)
{
    pvehicle->sPath = 0.0f;
    QW pos = PosLoWorld(pvehicle);
    for (int index = 0; index < pvehicle->pcrv->ccv; index++)
        ((VECTOR *)pvehicle->pcrv->apos)[index].z = FloatFromWord(LaneWordZ(pos));
}
