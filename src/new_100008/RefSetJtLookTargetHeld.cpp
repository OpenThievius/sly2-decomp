#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3ED0;
extern "C" void SetJtLookTargetHeld(BASIC *, int, int);

CRef RefSetJtLookTargetHeld(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3ED0;
    int arg1;
    int arg2;
    RefSetArgsFromSplice(2, args, &aotyp, &arg1, &arg2);
    CRef result;
    result.SetTag(TAGK_Void);
    SetJtLookTargetHeld(object, arg1, arg2);
    return result;
}
