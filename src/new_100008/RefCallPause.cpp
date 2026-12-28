#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct JSG;
extern "C" void AddSeqRecordPause(JSG *jsg, s32 oidTarget, s32 oidSubject, f32 dt);
extern "C" const ARGTYPES<3> RO_002A3CF0;

extern "C" CRef RefCallPause(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3CF0;
    float arg0;
    int arg1;
    int arg2;
    RefSetArgsFromSplice(3, args, &aotyp, &arg0, &arg1, &arg2);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordPause((JSG *)object, arg1, arg2, arg0);
    return ref;
}
