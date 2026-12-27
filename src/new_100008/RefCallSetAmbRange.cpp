#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3A80;
extern "C" void SetAmbRange(BASIC *, float, float);

CRef RefCallSetAmbRange(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3A80;
    float arg1;
    float arg2;
    RefSetArgsFromSplice(2, args, &aotyp, &arg1, &arg2);
    CRef result;
    result.SetTag(TAGK_Void);
    SetAmbRange(object, arg1, arg2);
    return result;
}
