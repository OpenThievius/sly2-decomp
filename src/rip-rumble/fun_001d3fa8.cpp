#include "types.h"
#include "vehiclegun.h"
extern "C" VEHICLEGUN *func_001D3FA8(VEHICLE *pvehicle, int id)
{
    for (int i = 0; i < pvehicle->cgun; i++) {
        if (pvehicle->apgun[i]->word_0x14 == id)
            return pvehicle->apgun[i];
    }
    return 0;
}
