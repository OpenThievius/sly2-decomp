#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" const ARGTYPES<6> RO_002A3E78;
struct JSG;
extern "C" void AddSeqRecordLift(JSG *jsg, s32 oidTarget, s32 oidGoal, s32 level, s32 fSnap, s32 oidSubject, s32 fAsync);

extern "C" CRef RefCallLift(BASIC *object, int count, CRef *args)
{
    ARGTYPES<6> aotyp = RO_002A3E78;
    int arg1, arg3, arg2, arg4, arg0, fAsync;
    RefSetArgsFromSplice(6, args, &aotyp, &arg1, &arg3, &arg2, &arg4, &arg0, &fAsync);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordLift((JSG *)object, arg1, arg3, arg2, arg4, arg0, fAsync);
    return ref;
}
