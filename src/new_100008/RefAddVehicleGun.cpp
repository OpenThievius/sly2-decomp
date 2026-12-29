#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct VEHICLE;
extern "C" void AddVehicleGun(VEHICLE *vehicle, int oid, int oidSm, int oidXf, int oidMuzzle);
extern "C" const ARGTYPES<4> RO_002A4048;

extern "C" CRef RefAddVehicleGun(BASIC *object, int count, CRef *args)
{
    ARGTYPES<4> aotyp = RO_002A4048;
    int arg0;
    int oidSm;
    int oidXf;
    int oidMuzzle;
    RefSetArgsFromSplice(4, args, &aotyp, &arg0, &oidSm, &oidXf, &oidMuzzle);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddVehicleGun((VEHICLE *)object, arg0, oidSm, oidXf, oidMuzzle);
    return ref;
}
