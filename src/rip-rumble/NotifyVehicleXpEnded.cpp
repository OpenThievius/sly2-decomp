// SPDX-License-Identifier: GPL-3.0-or-later
#include "vehicle.h"
extern "C" {
void DiscardSoXpsWith(SO *a, SO *b, struct XP **link);
extern "C" void func_001F5988(struct SO *pso, void *psoOther);

void NotifyVehicleXpEnded(VEHICLE *vehicle, SO *pso) {
    func_001F5988(vehicle, pso);
    for (s32 index = 0; index < vehicle->cwheel; index++) {
        DiscardSoXpsWith(vehicle, pso, (struct XP **)&vehicle->awheel[index].pxps);
    }
}
}
