#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3C70;
extern "C" void UseStepguardDeathAnimation__FP9STEPGUARDi3OID(BASIC *, int, int);

CRef RefUseStepguardDeathAnimation(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3C70;
    int arg;
    int oid;
    RefSetArgsFromSplice(2, args, &aotyp, &arg, &oid);
    CRef result;
    result.SetTag(TAGK_Void);
    UseStepguardDeathAnimation__FP9STEPGUARDi3OID(object, arg, oid);
    return result;
}
