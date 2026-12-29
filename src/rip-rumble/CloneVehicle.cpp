#include "vehiclegun.h"
extern "C" void *__builtin_new(unsigned int);
extern "C" void ClonePo(PO *ppo, PO *ppoSource);
extern "C" void CopyVehicleGun(VEHICLEGUN *, VEHICLEGUN *);
extern "C" char D_002C94A0;

extern "C" void CloneVehicle(VEHICLE *vehicle, VEHICLE *base)
{
    ClonePo(vehicle, base);
    for (int index = 0; index < vehicle->cgun; index++) {
        VEHICLEGUN *gunBase = vehicle->apgun[index];
        VEHICLEGUN *gun = (VEHICLEGUN *)__builtin_new(sizeof(VEHICLEGUN));
        gun->pframe = 0;
        gun->psidebag = 0;
        gun->vtable = &D_002C94A0;
        InitVehicleGun(gun, vehicle);
        CopyVehicleGun(gun, gunBase);
        vehicle->apgun[index] = gun;
    }
}
