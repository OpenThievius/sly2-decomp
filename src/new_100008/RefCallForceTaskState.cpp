#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void ForceTaskState(BASIC *, int, int);
extern const ARGTYPES<2> RO_002A4000;

CRef RefCallForceTaskState(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp;
    int first;
    int second;
    aotyp = RO_002A4000;
    RefSetArgsFromSplice(2, args, &aotyp, &first, &second);
    CRef ref;
    ref.SetTag(TAGK_Void);
    ForceTaskState(object, first, second);
    return ref;
}
