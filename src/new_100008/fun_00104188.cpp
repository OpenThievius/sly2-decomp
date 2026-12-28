#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct STEP;
struct BASIC;

extern "C" const ARGTYPES<2> RO_002A3B80;
extern "C" int NNextSensorState(BASIC *, STEP *pobj, int state);
extern "C" CRef func_00104188(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3B80;
    STEP *pobj;
    int state;
    CRef ref = RefSetArgsFromSplice(2, args, &aotyp, &pobj, &state);
    ref.SetS32(NNextSensorState(object, pobj, state));
    return ref;
}
