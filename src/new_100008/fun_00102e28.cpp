#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void UseGuardJumpAnimation(BASIC *, CRef *, int, float, float, float, float);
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
    UseGuardJumpAnimation(object, &list, oid, arg0, arg1, arg2, arg3);
    return ref;
}
