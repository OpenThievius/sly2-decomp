#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void func_001F8038(BASIC *, float, float);
extern const ARGTYPES<2> RO_002A3A80;

extern "C" CRef RefCallSetAloScrollingOffsets(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3A80;
    float du;
    float dv;
    RefSetArgsFromSplice(2, args, &aotyp, &du, &dv);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001F8038(object, du, dv);
    return ref;
}
