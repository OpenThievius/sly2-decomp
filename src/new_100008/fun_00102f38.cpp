#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct STEPGUARD;
extern "C" void UseGuardJumpAnimationImmediate(STEPGUARD *pstepguard, CRef *pref, int oid, float f0, float f1, float f2, float f3);
extern const ARGTYPES<6> RO_002A3B48;

extern "C" CRef func_00102F38(BASIC *object, int count, CRef *args)
{
    ARGTYPES<6> aotyp = RO_002A3B48;
    CRef list;
    list.m_tagk = TAGK_Nil;
    int oid;
    float arg0, arg1, arg2, arg3;
    RefSetArgsFromSplice(6, args, &aotyp, &list, &oid, &arg0, &arg1, &arg2, &arg3);
    CRef ref;
    ref.SetTag(TAGK_Void);
    UseGuardJumpAnimationImmediate((STEPGUARD *)object, &list, oid, arg0, arg1, arg2, arg3);
    return ref;
}
