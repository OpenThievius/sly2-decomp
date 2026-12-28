#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3B10;
extern "C" void SetSndbankVolumeFactor(BASIC *, int, int, float);

extern "C" CRef RefCallSetSndbankVolumeFactor(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3B10;
    int ibank;
    float volume;
    RefSetArgsFromSplice(2, args, &aotyp, &ibank, &volume);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetSndbankVolumeFactor(object, ibank, 0, volume);
    return ref;
}
