#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct BUTTON;
extern "C" void SetButtonRsmg(BUTTON *pbutton, int fOnTrigger, int oidRoot, int oidSM, int oidGoal);
extern const ARGTYPES<4> RO_002A3BF8;

extern "C" CRef RefCallSetButtonRsmg(BASIC *object, int count, CRef *args)
{
    int fOnTrigger;
    int oidRoot;
    int oidSM;
    int oidGoal;
    ARGTYPES<4> aotyp = RO_002A3BF8;
    RefSetArgsFromSplice(4, args, &aotyp, &fOnTrigger, &oidRoot, &oidSM, &oidGoal);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetButtonRsmg((BUTTON *)object, fOnTrigger, oidRoot, oidSM, oidGoal);
    return ref;
}
