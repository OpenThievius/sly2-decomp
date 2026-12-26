#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3B10;
extern "C" void SetSndbankVolumeFactor(BASIC *, int, int, float);
CRef RefCallSetSndbankVolumeFactor(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> types;
    int first;
    float second;
    types = RO_002A3B10;
    RefSetArgsFromSplice(2, args, &types, &first, &second);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetSndbankVolumeFactor(object, first, 0, second);
    return ref;
}
