#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" const ARGTYPES<4> RO_002A3CE0;
struct JSG;
extern "C" void AddSeqRecordCatch(JSG *jsg, s32 oidObject, s32 oidTarget, s32 sidDefault, s32 oidSubject);

extern "C" CRef RefCallCatch(BASIC *object, int count, CRef *args)
{
    ARGTYPES<4> aotyp = RO_002A3CE0;
    int arg0;
    int arg1;
    int arg2;
    int arg3;
    RefSetArgsFromSplice(4, args, &aotyp, &arg0, &arg1, &arg2, &arg3);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordCatch((JSG *)object, arg0, arg1, arg2, arg3);
    return ref;
}
