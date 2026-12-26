#include "vehiclegun.h"
extern "C" void *__builtin_new(unsigned int);
extern "C" void InitVehicleGun(VEHICLEGUN *, VEHICLE *);
extern "C" char D_002C94A0;

void AddVehicleGun(VEHICLE *vehicle, int word, int oidSm, int oidXf, int oidMuzzle)
{
    if ((u32)vehicle->cgun < 8) {
        VEHICLEGUN *gun = (VEHICLEGUN *)__builtin_new(0xB0);
        gun->pframe = 0;
        gun->vtable = &D_002C94A0;
        gun->psidebag = 0;
        InitVehicleGun(gun, vehicle);
        s32 count = vehicle->cgun;
        gun->word_0x14 = word;
        gun->oidSm = oidSm;
        gun->oidXf = oidXf;
        gun->oidMuzzle = oidMuzzle;
        vehicle->apgun[count] = gun;
        vehicle->cgun = count + 1;
    }
}
