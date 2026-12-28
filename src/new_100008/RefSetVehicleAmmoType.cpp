#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct VEHICLE;
extern "C" void SetVehicleAmmoType(VEHICLE *vehicle, int iammo, int cammoMax, float bias);
extern const ARGTYPES<3> RO_002A40E8;

extern "C" CRef RefSetVehicleAmmoType(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A40E8;
    int index;
    int cammoMax;
    float bias;
    RefSetArgsFromSplice(3, args, &aotyp, &index, &cammoMax, &bias);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetVehicleAmmoType((VEHICLE *)object, index, cammoMax, bias);
    return ref;
}
