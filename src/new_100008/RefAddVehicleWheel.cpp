#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct B8 { char b[8]; };
struct B12 { B8 x; int y; };
struct RANGE { float v[4]; };
extern "C" void AddVehicleWheel(BASIC *, int, RANGE *, float);
extern const B12 RO_002A40C8;

CRef RefAddVehicleWheel(BASIC *object, int count, CRef *args)
{
    B12 aotyp;
    RANGE range;
    int oid;
    float radius;
    aotyp = RO_002A40C8;
    RefSetArgsFromSplice(3, args, (const int *)&aotyp, &oid, &radius, &range);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddVehicleWheel(object, oid, &range, radius);
    return ref;
}
