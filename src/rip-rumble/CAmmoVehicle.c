/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "vehicle.h"

s32 CAmmoVehicle(struct VEHICLE *vehicle, s32 index) {
    return vehicle->aammo[index].cammo;
}
