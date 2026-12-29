#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
#include "bytes8.h"
struct VEHICLE;
extern "C" void AddVehicleWheel(VEHICLE *vehicle, s32 oid, BYTES8 *plmTravel, f32 radius);
extern const ARGTYPES<3> RO_002A40C8;

extern "C" CRef RefAddVehicleWheel(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A40C8;
    BYTES8 range;
    int oid;
    float radius;
    RefSetArgsFromSplice(3, args, &aotyp, &oid, &radius, &range);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddVehicleWheel((VEHICLE *)object, oid, &range, radius);
    return ref;
}
