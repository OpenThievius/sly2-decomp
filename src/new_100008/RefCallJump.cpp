#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" const ARGTYPES<5> RO_002A3D60;
struct JSG;
extern "C" void AddSeqRecordJump(JSG *jsg, s32 oidTarget, s32 arg1, s32 arg2, s32 fAsync, s32 oidSubject);

extern "C" CRef RefCallJump(BASIC *object, int count, CRef *args)
{
    ARGTYPES<5> aotyp = RO_002A3D60;
    int arg0;
    int arg1;
    int arg2;
    int fAsync;
    int arg3;
    RefSetArgsFromSplice(5, args, &aotyp, &arg0, &arg1, &arg2, &fAsync, &arg3);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordJump((JSG *)object, arg0, arg1, arg2, fAsync, arg3);
    return ref;
}
