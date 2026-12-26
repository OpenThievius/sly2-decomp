#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct RANGE { float v[4]; };
extern "C" void AddVehicleWheel(BASIC *, int, RANGE *, float);
extern const ARGTYPES<3> RO_002A40C8;

CRef RefAddVehicleWheel(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp;
    RANGE range;
    int oid;
    float radius;
    aotyp = RO_002A40C8;
    RefSetArgsFromSplice(3, args, &aotyp, &oid, &radius, &range);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddVehicleWheel(object, oid, &range, radius);
    return ref;
}
