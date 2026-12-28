#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct SCROLLER;
extern "C" const ARGTYPES<2> RO_002A3A80;
void SetScrollerMasterSpeeds(SCROLLER *, float, float);

extern "C" CRef RefCallSetScrollerMasterSpeeds(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3A80;
    float du;
    float dv;
    RefSetArgsFromSplice(2, args, &aotyp, &du, &dv);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetScrollerMasterSpeeds((SCROLLER *)object, du, dv);
    return ref;
}
