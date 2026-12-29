#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" const ARGTYPES<2> RO_002A40E0;
struct VEHICLE;
extern "C" void SetVehicleAmmo(struct VEHICLE *vehicle, s32 index, s32 cammo);

extern "C" CRef RefSetVehicleAmmo(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A40E0;
    int index;
    int ammo;
    RefSetArgsFromSplice(2, args, &aotyp, &index, &ammo);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetVehicleAmmo((VEHICLE *)object, index, ammo);
    return ref;
}
