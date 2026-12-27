#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

extern "C" const ARGTYPES<2> RO_002A3B18;
extern "C" void AddSeqRecordWait(void *, int, int);

extern "C" CRef RefCallWait(void *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3B18;
    int arg1;
    int arg2;
    RefSetArgsFromSplice(2, args, &aotyp, &arg1, &arg2);
    CRef result;
    result.SetTag(TAGK_Void);
    AddSeqRecordWait(object, arg1, arg2);
    return result;
}
