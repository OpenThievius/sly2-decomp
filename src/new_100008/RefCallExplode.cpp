#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" const ARGTYPES<4> RO_002A3DA0;
struct JSG;
extern "C" void AddSeqRecordExplode(JSG *jsg, s32 oidExplosion, s32 oidTarget, s32 oidExtra, f32 g);

extern "C" CRef RefCallExplode(BASIC *object, int count, CRef *args)
{
    ARGTYPES<4> aotyp = RO_002A3DA0;
    int arg0;
    int arg1;
    int arg2;
    float arg3;
    RefSetArgsFromSplice(4, args, &aotyp, &arg0, &arg1, &arg2, &arg3);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordExplode((JSG *)object, arg0, arg1, arg2, arg3);
    return ref;
}
