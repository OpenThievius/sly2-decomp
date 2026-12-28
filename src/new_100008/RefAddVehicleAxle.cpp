#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
#include "bytes8.h"
extern "C" void AddVehicleAxle(BASIC *, int, BYTES8 *);
extern const ARGTYPES<2> RO_002A40D8;

extern "C" CRef RefAddVehicleAxle(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A40D8;
    BYTES8 range;
    int oid;
    RefSetArgsFromSplice(2, args, &aotyp, &oid, &range);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddVehicleAxle(object, oid, &range);
    return ref;
}
