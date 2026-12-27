#include "types.h"
#include "vehicle.h"
extern "C" {
void AddVehicleAxle(VEHICLE *vehicle, int oid, BYTES8 *plmTurn) {
    unsigned int count = vehicle->caxle;
    if (count < sizeof(vehicle->aaxle) / sizeof(vehicle->aaxle[0])) {
        vehicle->caxle = count + 1;
        VEHICLEAXLE *axle = &vehicle->aaxle[count];
        axle->oid = oid;
        axle->field_0xC = *plmTurn;
    }
}
}
