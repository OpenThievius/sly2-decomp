#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3ED0;
extern "C" void SetJtLookTargetHeld(BASIC *, int, int);
CRef RefSetJtLookTargetHeld(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> types;
    int a;
    int b;
    types = RO_002A3ED0;
    RefSetArgsFromSplice(2, args, &types, &a, &b);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetJtLookTargetHeld(object, a, b);
    return ref;
}
