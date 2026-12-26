#include "types.h"
#include "vehicle.h"
int SeekBlotLabel(struct BLOT *, int, float);
void UpdateVehicleHpBlot(struct VEHICLE *vehicle) {
    struct BLOT *blot = vehicle->pblot;
    float fraction;
    if (blot != 0) {
        fraction = (float)vehicle->hp / (float)vehicle->hpMax;
        if (vehicle->fHpInverted != 0) {
            fraction = 1.0f - fraction;
        }
        SeekBlotLabel(blot, 0x34F, fraction);
    }
}
