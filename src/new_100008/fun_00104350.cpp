#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct AIMSTATE;
extern "C" void SetGuardAimOids(AIMSTATE *paim, int oidA, int oidB, int oidLabel);
extern const ARGTYPES<3> RO_002A3B88;

CRef Thunk_104350(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3B88;
    int oidA;
    int oidB;
    int oidLabel;
    RefSetArgsFromSplice(3, args, &aotyp, &oidA, &oidB, &oidLabel);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetGuardAimOids((AIMSTATE *)object, oidA, oidB, oidLabel);
    return ref;
}
