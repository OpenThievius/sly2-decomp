#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3C70;
extern "C" void AddSeqRecordSignalSequence(void *, int, int);

extern "C" CRef RefCallSignalSequence(void *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3C70;
    int arg1, arg2;
    RefSetArgsFromSplice(2, args, &aotyp, &arg1, &arg2);
    CRef result;
    result.SetTag(TAGK_Void);
    AddSeqRecordSignalSequence(object, arg1, arg2);
    return result;
}
