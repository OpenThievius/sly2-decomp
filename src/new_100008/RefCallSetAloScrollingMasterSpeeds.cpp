#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct SO;
extern "C" void SetAloScrollingMasterSpeeds(SO *alo, float du, float dv);
extern const ARGTYPES<2> RO_002A3A80;

extern "C" CRef RefCallSetAloScrollingMasterSpeeds(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3A80;
    float du;
    float dv;
    RefSetArgsFromSplice(2, args, &aotyp, &du, &dv);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetAloScrollingMasterSpeeds((SO *)object, du, dv);
    return ref;
}
