#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void UseGuardAnimationImmediate(BASIC *, CRef *, int, int);
extern const ARGTYPES<3> RO_002A3B20;

extern "C" CRef RefCallUseGuardAnimationImmediate(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3B20;
    CRef list;
    list.m_tagk = TAGK_Nil;
    int data, grf;
    RefSetArgsFromSplice(3, args, &aotyp, &list, &data, &grf);
    CRef ref;
    ref.SetTag(TAGK_Void);
    UseGuardAnimationImmediate(object, &list, data, grf);
    return ref;
}
