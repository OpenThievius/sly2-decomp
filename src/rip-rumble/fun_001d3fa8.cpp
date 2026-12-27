#include "types.h"
#include "vehiclegun.h"
extern "C" VEHICLEGUN *func_001D3FA8(VEHICLE *pvehicle, int oid)
{
    for (int igun = 0; igun < pvehicle->cgun; igun++) {
        if (pvehicle->apgun[igun]->oid == oid)
            return pvehicle->apgun[igun];
    }
    return 0;
}
