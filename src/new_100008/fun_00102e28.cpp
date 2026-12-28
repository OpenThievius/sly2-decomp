#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void UseGuardJumpAnimation(struct STEPGUARD *pguard, void *refList, s32 oid, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
extern const ARGTYPES<6> RO_002A3B48;

extern "C" CRef func_00102E28(BASIC *object, int count, CRef *args)
{
    ARGTYPES<6> aotyp = RO_002A3B48;
    CRef list;
    list.m_tagk = TAGK_Nil;
    int oid;
    float arg0, arg1, arg2, arg3;
    RefSetArgsFromSplice(6, args, &aotyp, &list, &oid, &arg0, &arg1, &arg2, &arg3);
    CRef ref;
    ref.SetTag(TAGK_Void);
    UseGuardJumpAnimation((struct STEPGUARD *)object, &list, oid, arg0, arg1, arg2, arg3);
    return ref;
}
