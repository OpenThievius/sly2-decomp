#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void UseGuardAnimation(BASIC *, CRef *, int, int);
extern const ARGTYPES<3> RO_002A3B20;

CRef RefCallUseGuardAnimation(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3B20;
    CRef crefArg;
    crefArg.m_tagk = TAGK_Nil;
    int a, b;
    RefSetArgsFromSplice(3, args, &aotyp, &crefArg, &a, &b);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    UseGuardAnimation(object, &crefArg, a, b);
    return refResult;
}
