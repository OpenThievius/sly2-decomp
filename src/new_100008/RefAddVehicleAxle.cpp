#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct RANGE { float v[4]; };
extern "C" void AddVehicleAxle(BASIC *, int, RANGE *);
extern const ARGTYPES<2> RO_002A40D8;

CRef RefAddVehicleAxle(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp;
    RANGE range;
    int oid;
    aotyp = RO_002A40D8;
    RefSetArgsFromSplice(2, args, &aotyp, &oid, &range);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddVehicleAxle(object, oid, &range);
    return ref;
}
