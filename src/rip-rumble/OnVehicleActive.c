/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "vehicle.h"
struct VEHICLE;
struct PO;

void OnPoActive(struct PO *ppo, int fActive);
void SetVehicleState(struct VEHICLE *vehicle, int state);

void OnVehicleActive(struct VEHICLE *vehicle, s32 fActive) {
    OnPoActive(vehicle, fActive);
    if (fActive != 0) {
        SetVehicleState(vehicle, VEHICLESTATE_Driven);
    } else if (vehicle->state == VEHICLESTATE_Driven) {
        SetVehicleState(vehicle, VEHICLESTATE_Parked);
    }
}
