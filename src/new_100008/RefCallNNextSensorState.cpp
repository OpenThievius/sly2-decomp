#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct STEP;
struct BASIC;

extern "C" const ARGTYPES<2> RO_002A3B80;
struct SENSOR;
extern "C" int NNextSensorState(SENSOR *psensor, STEP *pobj, int state);
extern "C" CRef RefCallNNextSensorState(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3B80;
    STEP *pobj;
    int state;
    CRef ref = RefSetArgsFromSplice(2, args, &aotyp, &pobj, &state);
    ref.SetS32(NNextSensorState((SENSOR *)object, pobj, state));
    return ref;
}
