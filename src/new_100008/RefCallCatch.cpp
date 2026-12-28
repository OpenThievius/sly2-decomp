#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" const ARGTYPES<4> RO_002A3CE0;
extern "C" void AddSeqRecordCatch(BASIC *, int, int, int, int);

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
    AddSeqRecordCatch(object, arg0, arg1, arg2, arg3);
    return ref;
}
