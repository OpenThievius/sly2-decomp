#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" const ARGTYPES<6> RO_002A3E78;
extern "C" void AddSeqRecordLift(BASIC *, int, int, int, int, int, int fAsync);

extern "C" CRef RefCallLift(BASIC *object, int count, CRef *args)
{
    ARGTYPES<6> aotyp = RO_002A3E78;
    int arg1, arg3, arg2, arg4, arg0, fAsync;
    RefSetArgsFromSplice(6, args, &aotyp, &arg1, &arg3, &arg2, &arg4, &arg0, &fAsync);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordLift(object, arg1, arg3, arg2, arg4, arg0, fAsync);
    return ref;
}
