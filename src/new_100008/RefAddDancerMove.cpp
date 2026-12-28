#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct DANCER;
extern "C" void AddDancerMove(DANCER *dancer, s32 button, s32 hitOid, s32 hitFlags, s32 wrongOid, s32 missedOid);
extern "C" const ARGTYPES<5> RO_002A4058;

extern "C" CRef RefAddDancerMove(BASIC *object, int count, CRef *args)
{
    int button;
    int hitOid;
    int hitFlags;
    int wrongOid;
    int missedOid;
    ARGTYPES<5> aotyp = RO_002A4058;
    RefSetArgsFromSplice(5, args, &aotyp, &button, &hitOid, &hitFlags, &wrongOid, &missedOid);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddDancerMove((DANCER *)object, button, hitOid, hitFlags, wrongOid, missedOid);
    return ref;
}
