#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3C70;
extern "C" void UseStepguardDeathAnimation__FP9STEPGUARDi3OID(BASIC *, int, int);
CRef RefUseStepguardDeathAnimation(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> types;
    int a;
    int b;
    types = RO_002A3C70;
    RefSetArgsFromSplice(2, args, &types, &a, &b);
    CRef ref;
    ref.SetTag(TAGK_Void);
    UseStepguardDeathAnimation__FP9STEPGUARDi3OID(object, a, b);
    return ref;
}
