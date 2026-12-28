#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void AddLaserBeam(BASIC *, int oid0, int mode0, int oid1, int mode1, float u0, float speed0, float period0, float u1, float speed1, float period1);
extern const ARGTYPES<10> RO_002A3C10;

extern "C" CRef RefCallAddBeam(BASIC *object, int count, CRef *args)
{
    ARGTYPES<10> aotyp = RO_002A3C10;
    int oid0;
    float u0, speed0, period0;
    int mode0;
    int oid1;
    float u1, speed1, period1;
    int mode1;
    RefSetArgsFromSplice(10, args, &aotyp, &oid0, &u0, &speed0, &period0, &mode0, &oid1, &u1, &speed1, &period1, &mode1);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddLaserBeam(object, oid0, mode0, oid1, mode1, u0, speed0, period0, u1, speed1, period1);
    return ref;
}
