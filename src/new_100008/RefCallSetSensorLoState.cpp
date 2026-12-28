#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct LO;
struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3B80;
struct SENSOR;
extern "C" void SetSensorLoState(SENSOR *sensor, LO *object, s32 state);
extern "C" CRef RefCallSetSensorLoState(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3B80;
    LO *plo;
    int state;
    RefSetArgsFromSplice(2, args, &aotyp, &plo, &state);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetSensorLoState((SENSOR *)object, plo, state);
    return ref;
}
