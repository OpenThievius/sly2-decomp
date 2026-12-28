#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3A80;
extern "C" void SetAmbRange(BASIC *, float, float);

extern "C" CRef RefCallSetAmbRange(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3A80;
    float lmMin;
    float lmMax;
    RefSetArgsFromSplice(2, args, &aotyp, &lmMin, &lmMax);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetAmbRange(object, lmMin, lmMax);
    return ref;
}
