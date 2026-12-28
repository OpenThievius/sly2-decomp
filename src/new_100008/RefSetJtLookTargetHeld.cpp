#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3ED0;
struct JT;
struct LO;
extern "C" void SetJtLookTargetHeld(JT *self, int kind, LO *plo);

extern "C" CRef RefSetJtLookTargetHeld(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3ED0;
    int arg0;
    LO *arg1;
    RefSetArgsFromSplice(2, args, &aotyp, &arg0, &arg1);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetJtLookTargetHeld((JT *)object, arg0, arg1);
    return ref;
}
