#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct GRAB;
extern "C" void func_001816E8(GRAB *grab, int fOnTrigger, int oidRoot, int oidSM, int oidGoal);
extern "C" const ARGTYPES<4> RO_002A3BF8;

extern "C" CRef RefGrab_FAddRsmg(BASIC *object, int count, CRef *args)
{
    ARGTYPES<4> aotyp = RO_002A3BF8;
    int fOnTrigger;
    int oidRoot;
    int oidSM;
    int oidGoal;
    RefSetArgsFromSplice(4, args, &aotyp, &fOnTrigger, &oidRoot, &oidSM, &oidGoal);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001816E8((GRAB *)object, fOnTrigger, oidRoot, oidSM, oidGoal);
    return ref;
}
