#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" const ARGTYPES<5> RO_002A3C98;
struct JSG;
extern "C" void AddSeqRecordSetSmGoal(JSG *jsg, int oidTarget, int oidSm, int oidGoal, int fAsync, int fSnap);

extern "C" CRef RefCallSetSmGoal(BASIC *object, int count, CRef *args)
{
    ARGTYPES<5> aotyp = RO_002A3C98;
    int arg0;
    int arg1;
    int arg2;
    int fAsync;
    int arg3;
    RefSetArgsFromSplice(5, args, &aotyp, &arg0, &arg1, &arg2, &fAsync, &arg3);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordSetSmGoal((JSG *)object, arg0, arg1, arg2, fAsync, arg3);
    return ref;
}
