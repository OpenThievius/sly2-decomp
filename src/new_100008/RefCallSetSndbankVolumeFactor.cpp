#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3B10;
extern "C" void SetSndbankVolumeFactor(BASIC *, int, int, float);

CRef RefCallSetSndbankVolumeFactor(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3B10;
    int arg;
    float factor;
    RefSetArgsFromSplice(2, args, &aotyp, &arg, &factor);
    CRef result;
    result.SetTag(TAGK_Void);
    SetSndbankVolumeFactor(object, arg, 0, factor);
    return result;
}
