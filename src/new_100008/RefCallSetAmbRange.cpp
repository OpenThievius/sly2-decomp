#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct SCROLLER;
extern "C" const ARGTYPES<2> RO_002A3A80;
extern "C" void SetAmbRange(BASIC *, float, float);
CRef RefCallSetAmbRange(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> types;
    float first;
    float second;
    types = RO_002A3A80;
    RefSetArgsFromSplice(2, args, &types, &first, &second);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetAmbRange(object, first, second);
    return ref;
}
