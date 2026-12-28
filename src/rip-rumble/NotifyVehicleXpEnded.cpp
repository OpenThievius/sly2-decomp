// SPDX-License-Identifier: GPL-3.0-or-later
#include "vehicle.h"
extern "C" {
void DiscardSoXpsWith(VEHICLE *vehicle, SO *pso, void **ppxps);
void func_001F5988(VEHICLE *vehicle, SO *pso);

void NotifyVehicleXpEnded(VEHICLE *vehicle, SO *pso) {
    func_001F5988(vehicle, pso);
    for (s32 index = 0; index < vehicle->cwheel; index++) {
        DiscardSoXpsWith(vehicle, pso, &vehicle->awheel[index].pxps);
    }
}
}
