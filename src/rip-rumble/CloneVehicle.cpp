#include "vehiclegun.h"
extern "C" void *__builtin_new(unsigned int);
extern "C" void ClonePo(VEHICLE *, VEHICLE *);
extern "C" void InitVehicleGun(VEHICLEGUN *, VEHICLE *);
extern "C" void CopyVehicleGun(VEHICLEGUN *, VEHICLEGUN *);
extern "C" char D_002C94A0;

void CloneVehicle(VEHICLE *vehicle, VEHICLE *base)
{
    ClonePo(vehicle, base);
    for (int index = 0; index < vehicle->cgun; index++) {
        VEHICLEGUN *old = vehicle->apgun[index];
        VEHICLEGUN *gun = (VEHICLEGUN *)__builtin_new(0xB0);
        gun->pframe = 0;
        gun->psidebag = 0;
        gun->vtable = &D_002C94A0;
        InitVehicleGun(gun, vehicle);
        CopyVehicleGun(gun, old);
        vehicle->apgun[index] = gun;
    }
}
