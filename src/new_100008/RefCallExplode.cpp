#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" const ARGTYPES<4> RO_002A3DA0;
extern "C" void AddSeqRecordExplode(BASIC *, int, int, int, float);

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
    AddSeqRecordExplode(object, arg0, arg1, arg2, arg3);
    return ref;
}
