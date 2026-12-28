#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void AddDancerMove(BASIC *, int button, int hitOid, int hitFlags, int wrongOid, int missedOid);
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
    AddDancerMove(object, button, hitOid, hitFlags, wrongOid, missedOid);
    return ref;
}
