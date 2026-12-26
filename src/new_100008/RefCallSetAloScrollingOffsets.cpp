#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void func_001F8038(BASIC *, float, float);
extern const ARGTYPES<2> RO_002A3A80;

CRef RefCallSetAloScrollingOffsets(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp;
    float a;
    float b;
    aotyp = RO_002A3A80;
    RefSetArgsFromSplice(2, args, &aotyp, &a, &b);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001F8038(object, a, b);
    return ref;
}
