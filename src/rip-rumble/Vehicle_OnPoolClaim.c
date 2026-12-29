/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "vehicle.h"

void SO_OnPoolClaim(struct SO *so, void *pool);
void ResetVehicle(struct VEHICLE *vehicle);

void Vehicle_OnPoolClaim(struct VEHICLE *vehicle, void *pool) {
    SO_OnPoolClaim(vehicle, pool);
    ResetVehicle(vehicle);
}
