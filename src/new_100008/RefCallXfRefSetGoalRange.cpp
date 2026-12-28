#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct OBJ;
extern "C" const ARGTYPES<4> RO_002A3FB0;
struct XFREF;
extern "C" void func_001F8B58(XFREF *ref, int xfk, int prio, float ga, float gb);

extern "C" CRef RefCallXfRefSetGoalRange(OBJ *object, int count, CRef *args)
{
    ARGTYPES<4> aotyp = RO_002A3FB0;
    int xfk;
    int priority;
    float ga;
    float gb;
    RefSetArgsFromSplice(4, args, &aotyp, &xfk, &priority, &ga, &gb);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001F8B58((XFREF *)object, xfk, priority, ga, gb);
    return ref;
}
