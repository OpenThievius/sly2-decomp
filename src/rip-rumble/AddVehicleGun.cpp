#include "vehiclegun.h"
extern "C" void *__builtin_new(unsigned int);
extern "C" char D_002C94A0;

extern "C" void AddVehicleGun(VEHICLE *vehicle, int oid, int oidSm, int oidXf, int oidMuzzle)
{
    if ((u32)vehicle->cgun < sizeof(vehicle->apgun) / sizeof(vehicle->apgun[0])) {
        VEHICLEGUN *gun = (VEHICLEGUN *)__builtin_new(sizeof(VEHICLEGUN));
        gun->pframe = 0;
        gun->vtable = &D_002C94A0;
        gun->psidebag = 0;
        InitVehicleGun(gun, vehicle);
        s32 count = vehicle->cgun;
        gun->oid = oid;
        gun->oidSm = oidSm;
        gun->oidXf = oidXf;
        gun->oidMuzzle = oidMuzzle;
        vehicle->apgun[count] = gun;
        vehicle->cgun = count + 1;
    }
}
