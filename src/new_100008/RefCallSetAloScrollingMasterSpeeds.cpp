#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void SetAloScrollingMasterSpeeds(BASIC *, float, float);
extern const ARGTYPES<2> RO_002A3A80;

CRef RefCallSetAloScrollingMasterSpeeds(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp;
    float a;
    float b;
    aotyp = RO_002A3A80;
    RefSetArgsFromSplice(2, args, &aotyp, &a, &b);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetAloScrollingMasterSpeeds(object, a, b);
    return ref;
}
