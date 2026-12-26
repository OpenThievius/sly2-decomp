#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct OBJ;
extern "C" const ARGTYPES<4> RO_002A3F40;
extern "C" void AddWrSwivelNoise(OBJ *, float, float, float, float);

CRef RefCallAddWrSwivelNoise(OBJ *object, int count, CRef *args)
{
    ARGTYPES<4> types;
    float a;
    float b;
    float c;
    float d;
    types = RO_002A3F40;
    RefSetArgsFromSplice(4, args, &types, &a, &b, &c, &d);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddWrSwivelNoise(object, a,b,c,d);
    return ref;
}
