#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" const ARGTYPES<4> RO_002A3C78;
struct JSG;
extern "C" void AddSeqRecordCallAnimation(JSG *jsg, s32 oidAseg, s32 oidTarget, s32 fAsync, s32 grfAnim);

extern "C" CRef RefCallCallAnimation(BASIC *object, int count, CRef *args)
{
    ARGTYPES<4> aotyp = RO_002A3C78;
    int arg0;
    int arg1;
    int fAsync;
    int arg2;
    RefSetArgsFromSplice(4, args, &aotyp, &arg0, &arg1, &fAsync, &arg2);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordCallAnimation((JSG *)object, arg0, arg1, fAsync, arg2);
    return ref;
}
