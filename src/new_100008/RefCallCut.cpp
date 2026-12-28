#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct JSG;
extern "C" void AddSeqRecordCut(JSG *jsg, s32 oidTarget, s32 arg1, s32 oidSubject);
extern "C" const ARGTYPES<3> RO_002A3C50;

extern "C" CRef RefCallCut(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3C50;
    int arg0;
    int arg1;
    int arg2;
    RefSetArgsFromSplice(3, args, &aotyp, &arg0, &arg1, &arg2);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordCut((JSG *)object, arg0, arg1, arg2);
    return ref;
}
