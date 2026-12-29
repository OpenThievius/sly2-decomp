#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern const ARGTYPES<2> RO_002A3B70;
struct STEPGUARD;
extern "C" void SetGuardRefLists(STEPGUARD *guard, CRef *candidates, CRef *blockers);

extern "C" CRef RefCallSetGuardRefLists(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3B70;
    CRef candidates;
    candidates.m_tagk = TAGK_Nil;
    CRef blockers;
    blockers.m_tagk = TAGK_Nil;
    RefSetArgsFromSplice(2, args, &aotyp, &candidates, &blockers);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetGuardRefLists((STEPGUARD *)object, &candidates, &blockers);
    return ref;
}
