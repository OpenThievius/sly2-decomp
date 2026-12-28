#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
#include "bytes8.h"
struct VEHICLE;
extern "C" void AddVehicleAxle(VEHICLE *vehicle, int oid, BYTES8 *plmTurn);
extern const ARGTYPES<2> RO_002A40D8;

extern "C" CRef RefAddVehicleAxle(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A40D8;
    BYTES8 range;
    int oid;
    RefSetArgsFromSplice(2, args, &aotyp, &oid, &range);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddVehicleAxle((VEHICLE *)object, oid, &range);
    return ref;
}
