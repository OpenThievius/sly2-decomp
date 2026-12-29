#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" const ARGTYPES<4> RO_002A3CC0;
struct JSG;
extern "C" void AddSeqRecordClimb(JSG *jsg, int oidTarget, int fAsync, int oidSubject, float dsDone);

extern "C" CRef RefCallClimb(BASIC *object, int count, CRef *args)
{
    ARGTYPES<4> aotyp = RO_002A3CC0;
    int arg0;
    float arg1;
    int fAsync;
    int arg2;
    RefSetArgsFromSplice(4, args, &aotyp, &arg0, &arg1, &fAsync, &arg2);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordClimb((JSG *)object, arg0, fAsync, arg2, arg1);
    return ref;
}
