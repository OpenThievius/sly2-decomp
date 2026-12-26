#include "types.h"
#include "vehicle.h"
extern "C" {
void AddVehicleAxle(VEHICLE *vehicle, int arg1, BYTES8 *arg2) {
    unsigned int count = vehicle->caxle;
    if (count < 4) {
        vehicle->caxle = count + 1;
        VEHICLEAXLE *axle = &vehicle->aaxle[count];
        axle->oid = arg1;
        axle->field_0xC = *arg2;
    }
}
}
